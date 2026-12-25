# PeerLink 🔗
### Batch Coordination System

**A place where students can connect, help each other, and stay in the loop.**

## About PeerLink

College life involves more than just attending classes and completing assignments. Sometimes you need help with a subject, want to find someone who shares your interests, or simply want to know what's happening in your batch.

I thought it would be interesting to bring some of these things together in one place. That's how I came up with **PeerLink**.

PeerLink is a simple command-line application built using C. It helps students manage their batch-related information, find classmates with similar skills and interests, share announcements, keep track of assignments, and stay updated about important dates and events.

The idea behind it is pretty straightforward: there are always people around us who know something we don't, and sometimes all we need is an easier way to connect with them.

## What does it actually do?

Here's a quick look at what you can do with PeerLink:

- **Batch Directory:** Add student profiles, view the complete directory, search students by name or roll number, and sort profiles alphabetically.

- **Find a Buddy:** Looking for someone who knows Python or shares your interests? Search by skills or interests and find matching classmates.

- **What's New?:** Add and view announcements to keep track of important batch updates.

- **Assignment Tracker:** Add assignments with their subjects and deadlines, view them whenever needed, and update their status from Pending to Completed.

- **Batch Help:** Search for a particular topic and find classmates whose listed skills match it.

- **Important Dates:** Keep a record of exams, activities, and other important events along with their dates and descriptions.

- **Search Everything:** Search across student profiles, assignments, announcements, and events using a single keyword.

## Built With

I used C to build this project and explored some important programming concepts along the way:

- C Programming
- Structures and Arrays
- Functions and Modular Programming
- File Handling
- String Manipulation
- Searching and Sorting

## How does it save information?

One thing I wanted was for the information to remain available even after closing the application.

So, instead of keeping everything only in memory, I used file handling to store data in separate text files.

- `students.txt` – Student information
- `assignments.txt` – Assignment details
- `announcements.txt` – Announcements
- `events.txt` – Important dates and events

Whenever the application starts, it loads the previously saved data. New records and updates are also saved to their respective files.

## Getting Started

Want to try it out? Here's how you can run it on your computer.

**1. Clone the repository**

```bash
git clone https://github.com/YOUR-USERNAME/YOUR-REPOSITORY-NAME.git
```

**2. Move into the project folder**

```bash
cd YOUR-REPOSITORY-NAME
```

**3. Compile the program using GCC**

```bash
gcc peerlink.c -o peerlink
```

**4. Run it**

Windows:
```bash
peerlink.exe
```

Linux/macOS:
```bash
./peerlink
```

That's it! You can now explore the different features through the main menu.

## A Few Things to Know

PeerLink is currently a basic command-line project, so it has some limitations:

- It can store up to 100 students, 100 assignments, 100 announcements, and 100 events.
- Data is stored locally in text files.
- It doesn't have a graphical interface yet.
- It doesn't support online communication or real-time sharing between different users.

## What I'd Like to Improve

This is something I'd like to keep building on. There are quite a few things that could make PeerLink better in the future:

- A proper graphical interface.
- Database integration for more organized data management.
- Student login and authentication.
- Assignment deadline reminders.
- Better search and filtering options.
- Online connectivity so students can share information with each other.

## A Little About the Development

This project gave me a chance to apply what I've been learning in C to something more practical.

While working on it, I got to understand how structures, arrays, functions, and file handling come together to build an actual application. I also learned the importance of breaking a large program into smaller functions and managing data properly.

The most fascinating thing i learnt is managing buffer inputs and how memory works and really new ways to think about solving problems.

It's not a perfect or finished product, but that's part of the process. There is still plenty of room to improve, and I hope to make it better as I learn more.

---

**Made with C and a lot of learning along the way.**

Developer:Yash Gupta
