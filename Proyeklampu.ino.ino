#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
const char* ssid = "123";
const char* password = "12345678";
#define LDR_PIN D0
#define LED1_PIN D1
#define LED2_PIN D2
#define LED3_PIN D3
ESP8266WebServer server(80);
bool overrideLED1 = false;
bool overrideLED2 = false;
bool overrideLED3 = false
bool manualLED1 = false;
bool manualLED2 = false;
bool manualLED3 = false
Variabel status tombol manual LED
void setup() {
Serial.begin(115200);
pinMode(LED1_PIN, OUTPUT);
pinMode(LED2_PIN, OUTPUT);
pinMode(LED3_PIN, OUTPUT);
pinMode(LDR_PIN, INPUT);
WiFi.mode(WIFI_STA);
WiFi.begin(ssid, password);
Serial.print("Connecting");
while (WiFi.status() !=
WL_CONNECTED) {
delay(500);
Serial.print(".");
Serial.println("\nConnected. IP: " +
WiFi.localIP().toString());
server.on("/", []() {
  <!DOCTYPE html>
  <html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Kendali Lampu IoT Berbasis LDR</title>
<style>
/* Reset default browser styles */
* {
margin: 0;
padding: 0;
box-sizing: border-box;
}
body {
font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
/* Gradient background merah putih */
background: linear-gradient(135deg, #FF0000, #FFFFFF); /* Merah ke Putih */
min-height: 100vh;
display: flex;
flex-direction: column;
align-items: center;
justify-content: center;
padding: 20px;
color: #333; /* Warna teks utama */
position: relative;
overflow-x: hidden;
/* Tambahkan background pattern bunga */
background-image: url('https://www.transparenttextures.com/patterns/light-floral.png'); /* Ganti dengan URL gambar bunga yang diinginkan */
background-repeat: repeat;
}
/* Login Form Styles */
.login-container {
display: flex;
flex-direction: column;
align-items: center;
justify-content: center;
width: 100%;
max-width: 400px;
background: rgba(255, 255, 255, 0.95);
border-radius: 20px;
box-shadow: 0 10px 20px rgba(0, 0, 0, 0.1);
padding: 30px;
text-align: center;
}
.login-container h2 {
color: #FF0000;
margin-bottom: 20px;
}
.login-container input {
width: 100%;
padding: 12px 15px;
margin: 10px 0;
border: 1px solid #ddd;
border-radius: 8px;
font-size: 16px;
}
.login-container button {
width: 100%;
padding: 12px;
margin-top: 15px;
background-color: #FF0000;
color: white;
border: none;
border-radius: 8px;
cursor: pointer;
font-size: 16px;
transition: all 0.3s ease;
}
.login-container button:hover {
background-color: #cc0000;
}
.error-message {
color: #FF0000;
margin-top: 10px;
font-size: 14px;
}
/* Main Content Styles (hidden by default) */
.main-content {
display: none;
width: 100%;
}
.designer-info {
position: absolute;
top: 10px;
left: 10px;
font-size: 0.7em;
color: rgba(51, 51, 51, 0.6);
text-shadow: 1px 1px 2px rgba(255, 255, 255, 0.8);
}
h1 {
margin-bottom: 20px;
font-size: 2.6rem;
text-shadow: 2px 2px 4px rgba(0, 0, 0, 0.2);
letter-spacing: 1px;
color: #FF0000; /* Warna judul lebih menonjol, cocok dengan merah */
}
.card {
background: rgba(255, 255, 255, 0.95); /* Latar belakang card lebih putih dan sedikit transparan */
color: #555;
border-radius: 20px;
box-shadow: 0 10px 20px rgba(0, 0, 0, 0.1);
padding: 30px 40px;
margin: 20px;
width: 90%;
max-width: 600px;
text-align: center;
transition: transform 0.3s ease, box-shadow 0.3s ease;
border: 1px solid #f0f0f0; /* Tambahkan border tipis */
}
.card:hover {
transform: translateY(-5px);
box-shadow: 0 15px 25px rgba(0, 0, 0, 0.15);
}
.card h2 {
margin-bottom: 20px;
font-size: 1.7rem;
color: #FF0000; /* Warna judul card, cocok dengan merah */
text-shadow: 1px 1px 2px rgba(255, 255, 255, 0.7);
border-bottom: 2px dotted #FFB6C1; /* Garis bawah putus-putus */
padding-bottom: 10px;
}
.button-group {
display: flex;
justify-content: center;
flex-wrap: wrap;
gap: 15px;
margin-top: 20px;
}
button {
padding: 12px 28px;
font-size: 16px;
border-radius: 10px;
border: none;
cursor: pointer;
transition: all 0.3s ease;
box-shadow: 0 3px 7px rgba(0, 0, 0, 0.1);
}
.on {
background-color: #ADD8E6; /* Biru muda yang lebih lembut */
color: #fff;
}
.off {
background-color: #696969; /* Abu-abu gelap yang lebih lembut dari hitam */
color: #fff;
}
.logout-btn {
background-color: #FF0000;
color: white;
position: absolute;
top: 10px;
right: 10px;
padding: 8px 15px;
font-size: 14px;
}
button:hover {
opacity: 0.9;
transform: scale(1.03);
box-shadow: 0 5px 10px rgba(0, 0, 0, 0.15);
}
table {
margin: 20px auto;
border-collapse: collapse;
width: 100%;
border-radius: 12px;
overflow: hidden;
box-shadow: 0 0 15px rgba(0, 0, 0, 0.05);
border: 1px solid #f0f0f0;
}
th,
td {
padding: 10px 15px;
text-align: left;
}
th {
background-color: #FF0000; /* Merah untuk header tabel */
color: #fff;
font-weight: bold;
}
tr:nth-child(even) {
background-color: #f9f9f9;
}
tr:hover {
background-color: #eee;
}
@media (max-width: 600px) {
h1 {
font-size: 2.0rem;
}
button {
width: 100%;
}
.card {
padding: 20px;
}
}
</style>
</head>
<body>
<!-- Login Form -->
<div class="login-container" id="loginForm">
<h2>Login</h2>
<input type="text" id="username" placeholder="Username" required>
<input type="password" id="password" placeholder="Password" required>
<button onclick="login()">Masuk</button>
<div class="error-message" id="errorMessage"></div>
</div>
<!-- Main Content (hidden until login) -->
<div class="main-content" id="mainContent">
<button class="logout-btn" onclick="logout()">Logout</button>
<h1>Kendali Lampu IoT Berbasis LDR</h1>
<div class="card">
<h2>Anggota Kelompok</h2>
<table>
<thead>
<tr>
<th>Nama</th>
<th>Kelas</th>
<th>NPM</th>
</tr>
</thead>
<tbody>
<tr>
<td>Chrisna Dwi Nugroho</td>
<td>3KB02</td>
<td>20122296</td>
</tr>
<tr>
<td>Dhaniel Arya Maulana</td>
<td>3KB02</td>
<td>20122365</td>
</tr>
<tr>
<td>Saddam Machmud</td>
<td>3KB02</td>
<td>21122328</td>
</tr>
<tr>
<td>Syariffudin Hidayat</td>
<td>3KB02</td>
<td>21122414</td>
</tr>
</tbody>
</table>
</div>
<div class="card">
<h2>Kontrol LED 1</h2>
<div class="button-group">
<button class="on" onclick="controlLED('on1')">Nyalakan</button>
<button class="off" onclick="controlLED('off1')">Matikan</button>
</div>
</div>
<div class="card">
<h2>Kontrol LED 2</h2>
<div class="button-group">
<button class="on" onclick="controlLED('on2')">Nyalakan</button>
<button class="off" onclick="controlLED('off2')">Matikan</button>
</div>
</div>
<div class="card">
<h2>Kontrol LED 2</h2>
<div class="button-group">
<button class="on" onclick="controlLED('on2')">Nyalakan</button>
<button class="off" onclick="controlLED('off2')">Matikan</button>
</div>
</div>
<button class="on" onclick="controlLED('on3')">Nyalakan</button>
<button class="off" onclick="controlLED('off3')">Matikan</button>
</div>
</div>
<div class="card">
<h2>History Login</h2>
<table id="loginHistory">
<thead>
<tr>
<th>Waktu</th>
<th>Status</th>
</tr>
</thead>
<tbody>
<!-- History akan diisi oleh JavaScript -->
</tbody>
</table>
</div>
</div>
<script>
// Daftar user yang valid (biasanya ini di server)
const validUsers = [
{ username: "admin", password: "admin123" },
{ username: "user1", password: "password1" },
{ username: "user2", password: "password2" }
];
// Fungsi untuk login
function login() {
const username = document.getElementById('username').value;
const password = document.getElementById('password').value;
const errorMessage = document.getElementById('errorMessage');
// Cek apakah username dan password valid
const isValidUser = validUsers.some(user =>
user.username === username && user.password === password
);
if (isValidUser) {
// Simpan status login di localStorage
localStorage.setItem('isLoggedIn', 'true');
localStorage.setItem('username', username);
// Sembunyikan form login dan tampilkan main content
document.getElementById('loginForm').style.display = 'none';
document.getElementById('mainContent').style.display = 'block';
// Tambahkan history login
addLoginHistory('Login berhasil');
} else {
errorMessage.textContent = 'Username atau password salah!';
addLoginHistory('Login gagal');
}
}
// Fungsi untuk logout
function logout() {
// Hapus status login
localStorage.removeItem('isLoggedIn');
localStorage.removeItem('username');
// Tampilkan form login dan sembunyikan main content
document.getElementById('loginForm').style.display = 'flex';
document.getElementById('mainContent').style.display = 'none';
// Reset form
document.getElementById('username').value = '';
document.getElementById('password').value = '';
document.getElementById('errorMessage').textContent = '';
// Tambahkan history logout
addLoginHistory('Logout');
}
// Fungsi untuk menambahkan history login/logout
function addLoginHistory(status) {
const historyTable = document.querySelector('#loginHistory tbody');
const now = new Date();
const timeString = now.toLocaleString();
const newRow = document.createElement('tr');
newRow.innerHTML = `
<td>${timeString}</td>
<td>${status}</td>
`;
historyTable.prepend(newRow);
// Simpan history di localStorage (maksimal 10 entri)
let history = JSON.parse(localStorage.getItem('loginHistory') || [];
history.unshift({ time: timeString, status: status });
if (history.length > 10) history = history.slice(0, 10);
localStorage.setItem('loginHistory', JSON.stringify(history));
}
// Fungsi untuk mengontrol LED
function controlLED(action) {
fetch(/${action})
.then(response => {
if (!response.ok) {
throw new Error('Network response was not ok');
}
return response.text();
})
.then(data => {
console.log(data);
// Tambahkan history kontrol LED
const now = new Date();
const timeString = now.toLocaleString();
addLoginHistory(LED ${action});
})
.catch(error => {
console.error('Error:', error);
});
}
// Cek status login saat halaman dimuat
window.onload = function() {
const isLoggedIn = localStorage.getItem('isLoggedIn');
const loginHistory = JSON.parse(localStorage.getItem('loginHistory')) || [];
// Load history dari localStorage
const historyTable = document.querySelector('#loginHistory tbody');
historyTable.innerHTML = '';
loginHistory.forEach(entry => {
const newRow = document.createElement('tr');
newRow.innerHTML = `
<td>${entry.time}</td>
<td>${entry.status}</td>
`;
historyTable.appendChild(newRow);
});
if (isLoggedIn === 'true') {
// User sudah login, tampilkan main content
document.getElementById('loginForm').style.display = 'none';
document.getElementById('mainContent').style.display = 'block';
} else {
// User belum login, tampilkan form login
document.getElementById('loginForm').style.display = 'flex';
document.getElementById('mainContent').style.display = 'none';
}
// Tambahkan event listener untuk enter key pada form login
document.getElementById('password').addEventListener('keypress', function(e) {
if (e.key === 'Enter') {
login();
}
});
};
</script>
</body>
</html>
)rawliteral";
server.send(200, "text/html", html);
});
server.on("/on1", []() {
overrideLED1 = true;
manualLED1 = true;
server.send(200, "text/plain", "OK");
});
server.on("/off1", []() {
overrideLED1 = true;
manualLED1 = false;
server.send(200, "text/plain", "OK");
});
server.on("/on2", []() {
overrideLED2 = true;
manualLED2 = true;
server.send(200, "text/plain", "OK");
});
server.on("/off2", []() {
overrideLED2 = true;
manualLED2 = false;
server.send(200, "text/plain", "OK");
});
server.on("/on3", []() {
overrideLED3 = true;
manualLED3 = true;
server.send(200, "text/plain", "OK");
});
server.on("/off3", []() {
overrideLED3 = true;
manualLED3 = false;
server.send(200, "text/plain", "OK");
});
server.begin();
int readLdrLogic() {
int val = analogRead(LDR_PIN);
// Serial.print("LDR Value: ");
// Serial.println(val);
int threshold = 500;
return (val >= threshold) ? 1 : 0;
}
void loop() {
server.handleClient();
int currentLdrState = readLdrLogic();
if (currentLdrState != lastLdrState) {
Serial.println("Perubahan cahaya
terdeteksi, override dimatikan.");
overrideLED1 = false;
overrideLED2 = false;
overrideLED3 = false;
lastLdrState = currentLdrState;
}
if (overrideLED1) {
digitalWrite(LED1_PIN,
manualLED1 ? HIGH : LOW);
} else {
digitalWrite(LED1_PIN,
(currentLdrState == 1) ? HIGH :
LOW);
}
if (overrideLED2) {
digitalWrite(LED2_PIN,
manualLED2 ? HIGH : LOW);
} else {
digitalWrite(LED2_PIN,
(currentLdrState == 1) ? HIGH :
LOW);
}
if (overrideLED3) {
digitalWrite(LED3_PIN,
manualLED3 ? HIGH : LOW);
} else {
digitalWrite(LED3_PIN,
(currentLdrState == 1) ? HIGH :
LOW);
}
delay(300);
}