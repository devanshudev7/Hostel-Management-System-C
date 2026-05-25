# Hostel-Management-System-C
A lightweight, CLI-based Hostel Management System in C featuring persistent binary storage, strict data validation, and automated room capacity tracking.



# 🏨 Hostel Management System (C-CLI)

A fast, lightweight console application written in C to manage student hostel accommodations. It uses persistent binary file storage and requires no database setup.

## ✨ Key Features

* **Persistent Storage:** Saves data locally using C binary file handling (`students.dat`).
* **Complete CRUD:** Easily Add, View, Edit, and Delete student records.
* **Strict Validation:** * Enforces a 9-character Student ID format (`DYYBBRRRR`).
  * Validates 10-digit contact numbers and specific engineering branches (CS, AD, ME, EC).
* **Smart Room Allocation:** Automatically tracks room capacities based on wing configurations (Doubles for Wing A, Triples for Wing B) and rejects overflow.
* **Clean UI:** Displays records in formatted ASCII tables.

