# 🔐 Smart Door Lock System (ESP8266 + Web + Telegram + Dynamic OTP)

## 📌 Overview

This project is an **Advanced Smart Door Lock System** built using **ESP8266**, **Servo Motor**, **Web Interface**, and **Telegram Bot integration**.

It provides **secure access control** using **dynamic OTP (One-Time Password)** with time-based validation, allowing users to unlock the door through a web interface after receiving OTP via Telegram.

---

## ⚙️ Features

* Dynamic OTP generation via Telegram
* Time-based OTP validation (30 seconds)
* Web-based OTP entry interface
* Secure access verification
* Servo motor door control
* Telegram alerts for actions
* Restricted access (authorized user only)
* Real-time system monitoring

---

## 🧠 Project Description

This system combines **embedded systems**, **web server**, and **cloud communication** to create a secure smart locking mechanism.

---

### 🔹 WiFi Connectivity

* ESP8266 connects to a WiFi network
* Once connected, it hosts a local web server
* The IP address is used to access the control page

---

### 🔹 Web Interface

* A simple HTML page is hosted on ESP8266

* Users can:

  * Enter OTP
  * Submit request to unlock door

* The server validates the OTP before granting access

---

### 🔹 Telegram Bot Integration

* A Telegram bot is used for secure communication

* Only authorized chat ID is allowed

* User sends command:

  * **"GET OTP"** → System generates OTP

* OTP is sent directly to the user

---

### 🔹 Dynamic OTP System

* A random 4-digit OTP is generated
* OTP is valid only for **30 seconds**
* Stored temporarily in memory

This prevents reuse and enhances security.

---

### 🔹 OTP Verification

When OTP is entered on the web page:

* System checks:

  * OTP correctness
  * OTP expiry time

* If valid:

  * Access granted

* If invalid:

  * Access denied

---

### 🔹 Servo Motor Control

* Servo acts as the door lock mechanism

Behavior:

* **0° → Locked**
* **90° → Unlocked**

After unlocking:

* Door remains open for a few seconds
* Automatically locks again

---

### 🔹 Security Mechanisms

* Only authorized Telegram user can request OTP
* OTP expires after a fixed time
* Invalid attempts are rejected
* Telegram alerts for all actions

---

## 🔄 Working Flow

1. ESP8266 connects to WiFi
2. User sends **"GET OTP"** via Telegram
3. System generates and sends OTP
4. User opens web page using IP address
5. User enters OTP
6. System verifies OTP and time validity
7. If valid:

   * Door unlocks
   * Telegram confirmation sent
8. If invalid:

   * Access denied message shown

---

## 🔐 Security Highlights

* Dynamic OTP authentication
* Time-based OTP expiration
* Authorized user restriction
* Web + Telegram dual verification
* Prevention of unauthorized access

---

## 🧠 Learning Outcomes

* ESP8266 WiFi programming
* Hosting web server on microcontroller
* Telegram Bot API integration
* OTP generation and validation logic
* Secure IoT system design
* Servo motor control

---

## 🚀 Future Enhancements

* HTTPS secure web interface
* Mobile app integration
* Biometric authentication
* Camera-based face recognition
* Cloud logging system
* Multi-user access control

---

## 👩‍💻 Author

**Amrutha D N**
