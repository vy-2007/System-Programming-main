# Screenshots & Sample Terminal Outputs

This directory contains demonstration snapshots and terminal session walkthroughs for the **Mini Command Shell**.

---

## 1. Interactive Shell Session

```
=========================================
           Welcome to Mini Shell          
  Type 'help' for commands or 'exit' to quit
=========================================

MiniShell> echo Hello Systems Programming!
Hello Systems Programming!

MiniShell> date
The current date is: Sun 07/26/2026

MiniShell> whoami
desktop-user\madhu

MiniShell> dir
 Volume in drive C has no label.
 Directory of C:\Users\madhu\.gemini\antigravity\scratch\Task-3-System-Programming

07/26/2026  06:25 PM    <DIR>          .
07/26/2026  06:25 PM    <DIR>          ..
07/26/2026  06:25 PM    <DIR>          include
07/26/2026  06:25 PM    <DIR>          src
07/26/2026  06:25 PM    <DIR>          logs
07/26/2026  06:25 PM               415 Makefile
07/26/2026  06:25 PM             1,085 README.md

MiniShell> history

--- Command History (4 entries) ---
  1. echo Hello Systems Programming!
  2. date
  3. whoami
  4. dir
-------------------------------------------

MiniShell> exit
Exiting Mini Shell. Goodbye!
```

---

## 2. Output Redirection (`>`)

```
MiniShell> dir > directory_listing.txt
Command executed successfully. Output saved to directory_listing.txt

MiniShell> type directory_listing.txt
 Volume in drive C has no label.
 Directory of C:\Users\madhu\.gemini\antigravity\scratch\Task-3-System-Programming
 ...
```

---

## 3. Error Handling Demonstrations

```
MiniShell> invalid_command_xyz
Error: Command failed or not found (Exit code: 1)

MiniShell> dir >
Error: Invalid syntax: Missing output filename after redirection operator '>'.

MiniShell> > output.txt
Error: Invalid syntax: Missing command before redirection operator '>'.
```

---

## 4. Persistent Logging Output (`logs/command_history.txt`)

```
========================================
Date & Time: 2026-07-26 18:25:01
Command:     echo Hello Systems Programming!
Status:      Success
========================================

========================================
Date & Time: 2026-07-26 18:25:05
Command:     invalid_command_xyz
Status:      Failed
Details:     Exit code: 1
========================================
```
