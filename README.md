# 🌐 Concurrent FTP Server (C Project)

## 📌 Description

The **Concurrent FTP Server** is a system-level networking application written in C that allows multiple clients to connect and transfer files simultaneously.

This project demonstrates core concepts of:

* Network programming
* Concurrency (multi-client handling)
* File transfer protocols
* Client-server architecture

An FTP server enables clients to upload, download, and manage files over a network. A **concurrent server** allows multiple users to interact with the server at the same time.

---

## 🚀 Features

* 🌐 Multi-client support (concurrent connections)
* 📤 File upload (PUT operation)
* 📥 File download (GET operation)
* 📂 Directory listing (LS command)
* 🔄 Change directory support (CD command)
* ⚡ Efficient socket-based communication
* 🧠 Demonstrates concurrency using processes/threads

---

## 🛠️ Technologies Used

* Language: **C**
* Platform: **Linux**
* Concepts:

  * Socket Programming (`socket`, `bind`, `listen`, `accept`)
  * File Handling (`open`, `read`, `write`)
  * Process/Thread Handling (`fork` / threads)
  * Client-Server Architecture
  * TCP/IP Networking

---

## ⚙️ How It Works

### 🔹 Server Side

* Creates a socket and binds it to a port
* Listens for incoming client connections
* For each client:

  * Creates a new process/thread (concurrency)
  * Handles commands independently

### 🔹 Client Side

* Connects to server using IP + port
* Sends commands like:

  * `ls` → list files
  * `get` → download file
  * `put` → upload file
  * `cd` → change directory

---

## 📂 Project Structure

```bash id="ftp1"
Concurrent_FTP_Server/
│── server.c
│── client.c
│── Makefile
│── README.md
```

---

## 🧑‍💻 Compilation & Execution

### 🔧 Compile

```bash id="ftp2"
gcc server.c -o server
gcc client.c -o client
```

### ▶️ Run Server

```bash id="ftp3"
./server
```

### ▶️ Run Client

```bash id="ftp4"
./client
```

---

## 🔒 Requirements

* Linux OS (Ubuntu recommended)
* GCC Compiler
* Basic knowledge of networking

---

## 📈 Future Improvements

* Add authentication (username/password)
* Implement secure FTP (SFTP/SSL)
* Add GUI client interface
* Support resume file transfer
* Improve error handling and logging

---

## 💡 Learning Outcomes

* Understanding of TCP/IP networking
* Building concurrent servers
* Handling multiple clients efficiently
* Real-world implementation of FTP protocol concepts

---

## 👤 Author

**Kartik Ganesh Jare**

---

## ⭐ Why This Project Matters

This project demonstrates **real-world system programming + networking skills**, making it highly valuable for:

* Backend Engineering
* System Programming
* Network Programming
* Distributed Systems
