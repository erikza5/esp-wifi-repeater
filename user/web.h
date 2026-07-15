#include "user_config.h"

/* ====================================================================
 * Modern Dark UI for ESP WiFi Repeater / NAT Router
 * Features:
 *   - Dark glassmorphism theme
 *   - WiFi scan list with signal strength bars
 *   - Responsive mobile-friendly layout
 *   - Fast & lightweight (no external dependencies)
 * ==================================================================== */

#define CSS_COMMON \
"<style>"\
"*{box-sizing:border-box;margin:0;padding:0}"\
"body{font-family:'Segoe UI',system-ui,sans-serif;background:linear-gradient(135deg,#0d1117 0%,#161b22 50%,#0d1117 100%);min-height:100vh;color:#c9d1d9;padding:16px}"\
".card{background:rgba(22,27,34,0.95);border:1px solid rgba(48,54,61,0.8);border-radius:12px;padding:20px;margin-bottom:16px;backdrop-filter:blur(10px)}"\
"h1{font-size:1.4em;font-weight:700;color:#58a6ff;margin-bottom:4px;display:flex;align-items:center;gap:8px}"\
"h1 .icon{font-size:1.2em}"\
".subtitle{font-size:0.8em;color:#8b949e;margin-bottom:20px}"\
"h2{font-size:1em;font-weight:600;color:#79c0ff;margin-bottom:12px;padding-bottom:8px;border-bottom:1px solid rgba(48,54,61,0.6);display:flex;align-items:center;gap:6px}"\
"label{display:block;font-size:0.8em;color:#8b949e;margin-bottom:4px;font-weight:500}"\
".field{margin-bottom:12px}"\
"input[type=text],input[type=password],select{width:100%;padding:8px 12px;background:rgba(13,17,23,0.8);border:1px solid rgba(48,54,61,0.8);border-radius:8px;color:#c9d1d9;font-size:0.9em;outline:none;transition:border-color 0.2s}"\
"input[type=text]:focus,input[type=password]:focus,select:focus{border-color:#58a6ff;box-shadow:0 0 0 2px rgba(88,166,255,0.1)}"\
"input[type=submit],.btn{background:linear-gradient(135deg,#238636,#2ea043);color:#fff;border:none;padding:9px 20px;border-radius:8px;font-size:0.9em;font-weight:600;cursor:pointer;transition:all 0.2s;width:100%;margin-top:4px}"\
"input[type=submit]:hover,.btn:hover{background:linear-gradient(135deg,#2ea043,#3fb950);transform:translateY(-1px);box-shadow:0 4px 12px rgba(46,160,67,0.3)}"\
".btn-danger{background:linear-gradient(135deg,#da3633,#f85149)}"\
".btn-danger:hover{background:linear-gradient(135deg,#f85149,#ff6b6b);box-shadow:0 4px 12px rgba(248,81,73,0.3)}"\
".btn-warning{background:linear-gradient(135deg,#9e6a03,#d29922)}"\
".btn-warning:hover{background:linear-gradient(135deg,#d29922,#e3b341);box-shadow:0 4px 12px rgba(210,153,34,0.3)}"\
".row{display:grid;grid-template-columns:1fr 1fr;gap:12px}"\
".check-row{display:flex;align-items:center;gap:8px;padding:4px 0}"\
"input[type=checkbox]{width:16px;height:16px;accent-color:#58a6ff;cursor:pointer}"\
".check-label{font-size:0.85em;color:#c9d1d9}"\
"/* Signal bars */"\
".wifi-list{margin-top:8px}"\
".wifi-item{display:flex;align-items:center;justify-content:space-between;padding:10px 12px;background:rgba(13,17,23,0.6);border:1px solid rgba(48,54,61,0.5);border-radius:8px;margin-bottom:6px;cursor:pointer;transition:all 0.15s}"\
".wifi-item:hover{border-color:#58a6ff;background:rgba(88,166,255,0.05)}"\
".wifi-info{flex:1}"\
".wifi-ssid{font-size:0.9em;font-weight:600;color:#c9d1d9}"\
".wifi-meta{font-size:0.75em;color:#8b949e;margin-top:2px}"\
".signal-bars{display:flex;align-items:flex-end;gap:2px;height:18px}"\
".bar{width:5px;background:rgba(48,54,61,0.5);border-radius:1px;transition:background 0.2s}"\
".bar.active{background:#2ea043}"\
".bar.good{background:#d29922}"\
".bar.fair{background:#f85149}"\
".bar-1{height:5px}.bar-2{height:8px}.bar-3{height:11px}.bar-4{height:14px}.bar-5{height:18px}"\
".lock-icon{font-size:0.8em;color:#8b949e;margin-left:6px}"\
".status{display:flex;align-items:center;gap:6px;font-size:0.8em;padding:6px 10px;border-radius:6px;margin-bottom:12px}"\
".status.ok{background:rgba(46,160,67,0.1);border:1px solid rgba(46,160,67,0.3);color:#3fb950}"\
".status.err{background:rgba(248,81,73,0.1);border:1px solid rgba(248,81,73,0.3);color:#f85149}"\
".dot{width:7px;height:7px;border-radius:50%;background:currentColor;animation:pulse 2s infinite}"\
"@keyframes pulse{0%,100%{opacity:1}50%{opacity:0.4}}"\
".scan-btn{background:linear-gradient(135deg,#1f4068,#1565c0);color:#79c0ff;border:1px solid rgba(88,166,255,0.3);padding:7px 14px;border-radius:8px;font-size:0.8em;font-weight:600;cursor:pointer;transition:all 0.2s;width:auto}"\
".scan-btn:hover{background:linear-gradient(135deg,#1565c0,#1976d2);box-shadow:0 3px 8px rgba(88,166,255,0.2)}"\
".scan-header{display:flex;justify-content:space-between;align-items:center;margin-bottom:10px}"\
".badge{font-size:0.7em;padding:2px 8px;border-radius:10px;font-weight:600;background:rgba(88,166,255,0.15);color:#58a6ff;border:1px solid rgba(88,166,255,0.2)}"\
"select option{background:#161b22;color:#c9d1d9}"\
"</style>"

#ifndef REPEATER_MODE

#define CONFIG_PAGE "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n\
<!DOCTYPE html>\
<html lang='id'>\
<head>\
<meta charset='UTF-8'>\
<meta name='viewport' content='width=device-width,initial-scale=1'>\
<title>ESP WiFi NAT Router</title>\
" CSS_COMMON "\
</head>\
<body>\
<div class='card'>\
<h1><span class='icon'>&#127759;</span>ESP WiFi NAT Router</h1>\
<p class='subtitle'>v" ESP_REPEATER_VERSION " &mdash; Konfigurasi Jaringan</p>\
<div id='main'>\
<script>\
if(window.location.search.substr(1)!=''){\
document.getElementById('main').innerHTML='<div class=\"status ok\"><span class=\"dot\"></span>Pengaturan baru telah dikirim, perangkat akan restart...</div><p style=\"color:#8b949e;font-size:0.85em\">Halaman akan refresh otomatis dalam 12 detik.</p>';\
setTimeout(function(){location.href='/'},12000);\
}\
</script>\
<div class='card' style='background:rgba(13,17,23,0.5);margin-bottom:0'>\
<h2>&#128246; Koneksi STA (Uplink)</h2>\
<form action='' method='GET'>\
<div class='field'><label>SSID Jaringan</label>\
<input type='text' name='ssid' id='ssid_inp' value='%s' placeholder='Nama WiFi'/></div>\
<div class='field'><label>Password</label>\
<input type='password' name='password' value='%s' placeholder='Password WiFi'/></div>\
<div class='check-row'>\
<input type='checkbox' name='am' value='mesh' id='amcb' %s>\
<label class='check-label' for='amcb'>&#129433; Auto-Mesh (koneksi otomatis ke repeater terkuat)</label>\
</div>\
<input type='submit' value='&#128268; Hubungkan'/>\
</form>\
<div class='scan-header' style='margin-top:16px'>\
<span style='font-size:0.85em;color:#8b949e'>Jaringan WiFi Tersedia:</span>\
<button class='scan-btn' onclick='doScan()'>&#128246; Scan Sekarang</button>\
</div>\
<div id='scanlist' class='wifi-list'><div style='color:#8b949e;font-size:0.8em;text-align:center;padding:12px'>Klik Scan untuk mencari jaringan WiFi</div></div>\
</div>\
<div class='card' style='background:rgba(13,17,23,0.5);margin-bottom:0;margin-top:12px'>\
<h2>&#128225; Pengaturan AP (SoftAP)</h2>\
<form action='' method='GET'>\
<div class='field'><label>SSID AP</label>\
<input type='text' name='ap_ssid' value='%s' placeholder='Nama AP Anda'/></div>\
<div class='field'><label>Password AP</label>\
<input type='text' name='ap_password' value='%s' placeholder='Min. 8 karakter'/></div>\
<div class='field'><label>Keamanan</label>\
<select name='ap_open'>\
<option value='open'%s>&#128275; Open (Tanpa Password)</option>\
<option value='wpa2'%s>&#128274; WPA2 Personal</option>\
</select></div>\
<div class='field'><label>Subnet IP</label>\
<input type='text' name='network' value='%d.%d.%d.%d' placeholder='192.168.4.0'/></div>\
<input type='submit' value='&#128190; Simpan Pengaturan AP'/>\
</form>\
</div>\
<div class='row' style='margin-top:12px'>\
<form action='' method='GET'>\
<div class='card' style='background:rgba(13,17,23,0.5);margin-bottom:0'>\
<h2>&#128274; Kunci Konfigurasi</h2>\
<div class='check-row'><input type='checkbox' name='lock' value='l' id='lcb'><label class='check-label' for='lcb'>Kunci perangkat</label></div>\
<input type='submit' name='dolock' value='Kunci' class='btn btn-warning' style='margin-top:8px'/>\
</div></form>\
<form action='' method='GET'>\
<div class='card' style='background:rgba(13,17,23,0.5);margin-bottom:0'>\
<h2>&#128260; Manajemen</h2>\
<p style='font-size:0.8em;color:#8b949e;margin-bottom:8px'>Restart perangkat untuk menerapkan perubahan.</p>\
<input type='submit' name='reset' value='&#9851; Restart' class='btn btn-danger'/>\
</div></form>\
</div>\
</div>\
</div>\
<script>\
function sigBars(rssi){\
var b=rssi>=-55?5:rssi>=-65?4:rssi>=-75?3:rssi>=-85?2:1;\
var cls=b>=4?'active':b>=3?'good':'fair';\
var h='<div class=\"signal-bars\">';\
for(var i=1;i<=5;i++)h+='<div class=\"bar bar-'+i+(i<=b?' '+cls:'')+'\"></div>';\
return h+'</div>';\
}\
function sigText(rssi){\
if(rssi>=-55)return'Sangat Kuat';\
if(rssi>=-65)return'Kuat';\
if(rssi>=-75)return'Sedang';\
if(rssi>=-85)return'Lemah';\
return'Sangat Lemah';\
}\
function doScan(){\
var sl=document.getElementById('scanlist');\
sl.innerHTML='<div style=\"color:#8b949e;font-size:0.8em;text-align:center;padding:16px\">&#128246; Scanning...</div>';\
var xhr=new XMLHttpRequest();\
xhr.open('GET','/?scan=1',true);\
xhr.onreadystatechange=function(){\
if(xhr.readyState==4){\
try{\
var d=JSON.parse(xhr.responseText);\
if(!d.length){sl.innerHTML='<div style=\"color:#8b949e;font-size:0.8em;text-align:center;padding:12px\">Tidak ada jaringan ditemukan</div>';return;}\
var h='';\
d.forEach(function(n){\
h+='<div class=\"wifi-item\" onclick=\"document.getElementById(\\\"ssid_inp\\\").value=\\\"'+n.ssid+'\\\"\">';\
h+='<div class=\"wifi-info\">';\
h+='<div class=\"wifi-ssid\">'+n.ssid+(n.enc?'<span class=\"lock-icon\">&#128274;</span>':'')+'</div>';\
h+='<div class=\"wifi-meta\">'+sigText(n.rssi)+' ('+n.rssi+' dBm) &bull; CH'+n.ch+'</div>';\
h+='</div>'+sigBars(n.rssi)+'</div>';\
});\
sl.innerHTML=h;\
}catch(e){\
sl.innerHTML='<div style=\"color:#f85149;font-size:0.8em;padding:8px\">Error parsing scan result</div>';\
}\
}\
};\
xhr.send();\
}\
</script>\
</body></html>\
"

#else  /* REPEATER_MODE */

#define CONFIG_PAGE "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n\
<!DOCTYPE html>\
<html lang='id'>\
<head>\
<meta charset='UTF-8'>\
<meta name='viewport' content='width=device-width,initial-scale=1'>\
<title>ESP WiFi Repeater</title>\
" CSS_COMMON "\
</head>\
<body>\
<div class='card'>\
<h1><span class='icon'>&#128257;</span>ESP WiFi Repeater</h1>\
<p class='subtitle'>v" ESP_REPEATER_VERSION " &mdash; Mode Repeater (Layer 2 Bridge)</p>\
<div id='main'>\
<script>\
if(window.location.search.substr(1)!=''){\
document.getElementById('main').innerHTML='<div class=\"status ok\"><span class=\"dot\"></span>Pengaturan baru telah dikirim, perangkat akan restart...</div><p style=\"color:#8b949e;font-size:0.85em\">Halaman akan refresh otomatis dalam 12 detik.</p>';\
setTimeout(function(){location.href='/'},12000);\
}\
</script>\
<div class='card' style='background:rgba(13,17,23,0.5);margin-bottom:0'>\
<h2>&#128246; Koneksi STA (Uplink ke Router)</h2>\
<form action='' method='GET'>\
<div class='field'><label>SSID Jaringan</label>\
<input type='text' name='ssid' id='ssid_inp' value='%s' placeholder='Nama WiFi'/></div>\
<div class='field'><label>Password</label>\
<input type='password' name='password' value='%s' placeholder='Password WiFi'/></div>\
<input type='submit' value='&#128268; Hubungkan'/>\
</form>\
<div class='scan-header' style='margin-top:16px'>\
<span style='font-size:0.85em;color:#8b949e'>Jaringan WiFi Tersedia:</span>\
<button class='scan-btn' onclick='doScan()'>&#128246; Scan Sekarang</button>\
</div>\
<div id='scanlist' class='wifi-list'><div style='color:#8b949e;font-size:0.8em;text-align:center;padding:12px'>Klik Scan untuk mencari jaringan WiFi</div></div>\
</div>\
<div class='card' style='background:rgba(13,17,23,0.5);margin-bottom:0;margin-top:12px'>\
<h2>&#128225; Pengaturan AP (Hotspot Repeater)</h2>\
<form action='' method='GET'>\
<div class='field'><label>SSID AP</label>\
<input type='text' name='ap_ssid' value='%s' placeholder='Nama AP Anda'/></div>\
<div class='field'><label>Password AP</label>\
<input type='text' name='ap_password' value='%s' placeholder='Min. 8 karakter'/></div>\
<div class='field'><label>Keamanan</label>\
<select name='ap_open'>\
<option value='open'%s>&#128275; Open (Tanpa Password)</option>\
<option value='wpa2'%s>&#128274; WPA2 Personal</option>\
</select></div>\
<input type='submit' value='&#128190; Simpan Pengaturan AP'/>\
</form>\
</div>\
<div class='row' style='margin-top:12px'>\
<form action='' method='GET'>\
<div class='card' style='background:rgba(13,17,23,0.5);margin-bottom:0'>\
<h2>&#128274; Kunci Konfigurasi</h2>\
<div class='check-row'><input type='checkbox' name='lock' value='l' id='lcb'><label class='check-label' for='lcb'>Kunci perangkat</label></div>\
<input type='submit' name='dolock' value='Kunci' class='btn btn-warning' style='margin-top:8px'/>\
</div></form>\
<form action='' method='GET'>\
<div class='card' style='background:rgba(13,17,23,0.5);margin-bottom:0'>\
<h2>&#128260; Manajemen</h2>\
<p style='font-size:0.8em;color:#8b949e;margin-bottom:8px'>Restart perangkat untuk menerapkan perubahan.</p>\
<input type='submit' name='reset' value='&#9851; Restart' class='btn btn-danger'/>\
</div></form>\
</div>\
</div>\
</div>\
<script>\
function sigBars(rssi){\
var b=rssi>=-55?5:rssi>=-65?4:rssi>=-75?3:rssi>=-85?2:1;\
var cls=b>=4?'active':b>=3?'good':'fair';\
var h='<div class=\"signal-bars\">';\
for(var i=1;i<=5;i++)h+='<div class=\"bar bar-'+i+(i<=b?' '+cls:'')+'\"></div>';\
return h+'</div>';\
}\
function sigText(rssi){\
if(rssi>=-55)return'Sangat Kuat';\
if(rssi>=-65)return'Kuat';\
if(rssi>=-75)return'Sedang';\
if(rssi>=-85)return'Lemah';\
return'Sangat Lemah';\
}\
function doScan(){\
var sl=document.getElementById('scanlist');\
sl.innerHTML='<div style=\"color:#8b949e;font-size:0.8em;text-align:center;padding:16px\">&#128246; Scanning...</div>';\
var xhr=new XMLHttpRequest();\
xhr.open('GET','/?scan=1',true);\
xhr.onreadystatechange=function(){\
if(xhr.readyState==4){\
try{\
var d=JSON.parse(xhr.responseText);\
if(!d.length){sl.innerHTML='<div style=\"color:#8b949e;font-size:0.8em;text-align:center;padding:12px\">Tidak ada jaringan ditemukan</div>';return;}\
var h='';\
d.forEach(function(n){\
h+='<div class=\"wifi-item\" onclick=\"document.getElementById(\\\"ssid_inp\\\").value=\\\"'+n.ssid+'\\\"\">';\
h+='<div class=\"wifi-info\">';\
h+='<div class=\"wifi-ssid\">'+n.ssid+(n.enc?'<span class=\"lock-icon\">&#128274;</span>':'')+'</div>';\
h+='<div class=\"wifi-meta\">'+sigText(n.rssi)+' ('+n.rssi+' dBm) &bull; CH'+n.ch+'</div>';\
h+='</div>'+sigBars(n.rssi)+'</div>';\
});\
sl.innerHTML=h;\
}catch(e){\
sl.innerHTML='<div style=\"color:#f85149;font-size:0.8em;padding:8px\">Error parsing scan result</div>';\
}\
}\
};\
xhr.send();\
}\
</script>\
</body></html>\
"

#endif /* REPEATER_MODE */

#define LOCK_PAGE "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n\
<!DOCTYPE html>\
<html lang='id'>\
<head>\
<meta charset='UTF-8'>\
<meta name='viewport' content='width=device-width,initial-scale=1'>\
<title>ESP WiFi Router - Terkunci</title>\
" CSS_COMMON "\
</head>\
<body>\
<div class='card'>\
<h1><span class='icon'>&#128274;</span>Konfigurasi Terkunci</h1>\
<p class='subtitle'>Masukkan password untuk mengakses konfigurasi</p>\
<div id='main'>\
<script>\
if(window.location.search.substr(1)!=''){\
document.getElementById('main').innerHTML='<div class=\"status ok\"><span class=\"dot\"></span>Permintaan unlock dikirim...</div>';\
setTimeout(function(){location.href='/'},1500);\
}\
</script>\
<div class='card' style='background:rgba(13,17,23,0.5);margin-bottom:0'>\
<h2>&#128272; Unlock Perangkat</h2>\
<form autocomplete='off' action='' method='GET'>\
<div class='field'><label>Password</label>\
<input type='password' name='unlock_password' placeholder='Masukkan password...'/></div>\
<input type='submit' value='&#128275; Buka Kunci'/>\
</form>\
<p style='font-size:0.75em;color:#8b949e;margin-top:10px'>&#128161; Default: password STA digunakan sebagai kunci</p>\
</div>\
</div>\
</div>\
</body></html>\
"

/* Scan JSON endpoint response */
#define SCAN_RESULT_JSON_HEADER "HTTP/1.0 200 OK\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\n\r\n["
#define SCAN_RESULT_JSON_ENTRY "{\"ssid\":\"%s\",\"rssi\":%d,\"ch\":%d,\"enc\":%d}"
#define SCAN_RESULT_JSON_FOOTER "]"
