import os
import sys
import subprocess
import shutil

# Build script for Windows to compile esp_wifi_repeater without Make/MSYS2
# Uses PlatformIO's toolchain and downloaded ESP8266 Non-OS SDK.

# Paths
SDK_DIR = r"C:\Users\Ryzer\esp-sdk\ESP8266_NONOS_SDK-3.0.4"
TOOLCHAIN_BIN = r"C:\Users\Ryzer\AppData\Local\Python\pythoncore-3.14-64\Scripts"
XTENSA_BIN = r"C:\Users\Ryzer\.platformio\packages\toolchain-xtensa\bin"
CC = os.path.join(XTENSA_BIN, "xtensa-lx106-elf-gcc.exe")
AR = os.path.join(XTENSA_BIN, "xtensa-lx106-elf-ar.exe")
LD = os.path.join(XTENSA_BIN, "xtensa-lx106-elf-gcc.exe")
ESPTOOL = os.path.join(XTENSA_BIN, "esptool.exe") # Fallback to standard command if platformio esptoolpy is available

# If esptool isn't directly in bin, we can use platformio run command or find esptool.py
PIO_CORE_DIR = r"C:\Users\Ryzer\.platformio\packages\tool-esptoolpy"
if os.path.exists(PIO_CORE_DIR):
    for root, dirs, files in os.walk(PIO_CORE_DIR):
        if "esptool.py" in files:
            ESPTOOL_PY = os.path.join(root, "esptool.py")
            break
else:
    ESPTOOL_PY = "esptool.py"

def run_command(cmd, shell=False):
    print("Running:", " ".join(cmd) if isinstance(cmd, list) else cmd)
    result = subprocess.run(cmd, shell=shell, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    if result.returncode != 0:
        print("ERROR:")
        print(result.stdout)
        print(result.stderr)
        sys.exit(1)
    return result.stdout

def compile_repeater(variant="default"):
    print(f"=== COMPILING VARIANT: {variant} ===")
    
    # 1. Setup build directories
    build_base = "build_" + variant
    fw_base = "firmware" if variant == "default" else "firmware-repeater"
    
    os.makedirs(build_base, exist_ok=True)
    os.makedirs(fw_base, exist_ok=True)
    
    # Modules to compile
    modules = ["driver", "user", "mqtt", "easygpio"]
    for m in modules:
        os.makedirs(os.path.join(build_base, m), exist_ok=True)
        
    # Include directories - order matters!
    # The project's own include/ has esp-open-lwip headers (with NAPT).
    # We must NOT include the SDK's third_party/include which has a different lwip.
    includes = [
        "-Iinclude",
    ]
    for m in modules:
        includes.append(f"-I{m}")
        includes.append(f"-I{m}/include")
    includes += [
        f"-I{os.path.join(SDK_DIR, 'include')}",
        f"-I{os.path.join(SDK_DIR, 'include', 'json')}",
    ]
        
    # Compiler flags
    cflags = [
        "-Os", "-g", "-O2", "-Wpointer-arith", "-Wundef", "-Wl,-EL",
        "-fno-inline-functions", "-nostdlib", "-mlongcalls", "-mtext-section-literals",
        "-D__ets__", "-DICACHE_FLASH", "-DLWIP_OPEN_SRC", "-DUSE_OPTIMIZE_PRINTF",
        "-w"   # suppress warnings on legacy non-os sdk code
    ]
    
    if variant == "bridge":
        cflags.append("-DREPEATER_MODE")
        cflags.append("-include")
        cflags.append("user/user_config_bridge.h")
        
    # Find all source files
    src_files = []
    for m in modules:
        for f in os.listdir(m):
            if f.endswith(".c"):
                src_files.append(os.path.join(m, f))
                
    # Compile each file to object file
    obj_files = []
    for src in src_files:
        obj = os.path.join(build_base, src.replace(".c", ".o"))
        cmd = [CC] + includes + cflags + ["-c", src, "-o", obj]
        print(f"Compiling {src}...")
        run_command(cmd)
        obj_files.append(obj)
        
    # 2. Archive object files
    app_ar = os.path.join(build_base, "app_app.a")
    # Delete old archive if exists
    if os.path.exists(app_ar):
        os.remove(app_ar)
    # create archive
    # command: ar cru app_app.a obj1 obj2 ...
    cmd = [AR, "cru", app_ar] + obj_files
    print("Archiving objects...")
    run_command(cmd)
    
    # 3. Link for rom0 (0x02000)
    target_out = os.path.join(build_base, "app.out")
    ldflags = [
        "-nostdlib", "-Wl,--no-check-sections", "-u", "call_user_start", 
        "-Wl,-static", "-L.", f"-L{os.path.join(SDK_DIR, 'ld')}"
    ]
    libs = [
        "-lc", "-lgcc", "-lhal", "-lpp", "-lphy", "-lnet80211", 
        "-llwip_open_napt", "-lwpa", "-lwpa2", "-lmain", "-lcrypto"
    ]
    
    # Compile rom0
    print("Linking ROM0 (0x02000)...")
    cmd = [LD, f"-L{build_base}", "-Trom0.ld"] + ldflags + ["-Wl,--start-group"] + libs + [app_ar, "-Wl,--end-group", "-o", target_out]
    run_command(cmd)
    
    # Convert elf to bin for ROM0
    print("Generating bin for ROM0...")
    rom0_bin = os.path.join(fw_base, "0x02000.bin")
    cmd = [sys.executable, ESPTOOL_PY, "elf2image", "--version=2", target_out, "-o", rom0_bin]
    run_command(cmd)
    
    # Link for rom1 (0x82000)
    print("Linking ROM1 (0x82000)...")
    cmd = [LD, f"-L{build_base}", "-Trom1.ld"] + ldflags + ["-Wl,--start-group"] + libs + [app_ar, "-Wl,--end-group", "-o", target_out]
    run_command(cmd)
    
    # Convert elf to bin for ROM1
    print("Generating bin for ROM1...")
    rom1_bin = os.path.join(fw_base, "0x82000.bin")
    cmd = [sys.executable, ESPTOOL_PY, "elf2image", "--version=2", target_out, "-o", rom1_bin]
    run_command(cmd)
    
    # Copy rboot.bin
    print("Copying rboot.bin...")
    shutil.copy("rboot.bin", os.path.join(fw_base, "0x00000.bin"))
    
    print(f"=== VARIANT {variant} SUCCESS ===")

if __name__ == "__main__":
    # Check if SDK exists
    if not os.path.exists(SDK_DIR):
        print(f"Error: ESP8266 SDK not found at {SDK_DIR}")
        sys.exit(1)
        
    compile_repeater("default")
    compile_repeater("bridge")
    print("ALL BUILDS COMPLETED SUCCESSFULLY!")
