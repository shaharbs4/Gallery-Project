# Gallery Application

A C++ desktop gallery application developed as part of the **Magshimim Cyber Program**.

The project evolved through multiple versions, introducing persistent data storage, version control workflows, bug fixes, and Windows API integration.

## Technologies

* **C++**
* **SQLite**
* **SQL**
* **Object-Oriented Programming**
* **Git**
* **Windows API (WinAPI)**

## Project Overview

The application manages users, albums, pictures, tags, and user statistics.

The project was developed incrementally through several versions, with each version introducing new functionality and infrastructure improvements.

## Versions

### V1.0.0 — Initial Version

The initial gallery application provided the basic functionality for managing:

* Users
* Albums
* Pictures
* Tags
* User statistics

The initial implementation stored application data in memory.

### V1.0.1 — Versioning, System Information and Bug Fixes

Introduced a structured Git-based development workflow and added:

* Version management
* System information display at application startup
* Bug fixes for album listing
* User removal
* User statistics

Development was organized using Git branches and merge requests.

### V1.0.2 — Database Persistence

Replaced in-memory data management with persistent storage using **SQLite**.

Implemented a `DatabaseAccess` class based on the existing `IDataAccess` interface.

The database layer supports operations such as:

* Creating and deleting users
* Creating and deleting albums
* Adding and removing pictures
* Tagging and untagging users
* Retrieving albums and pictures
* User statistics
* Database initialization and cleanup

The project uses a data-access abstraction to separate application logic from the underlying storage implementation.

### V1.0.3 — Windows API Integration

Added the ability to open pictures using external Windows applications.

The feature uses the **Windows API** to create and manage external processes.

Implemented functionality includes:

* Opening pictures with external applications
* Supporting multiple external image viewers
* Waiting for external processes to finish
* Handling `Ctrl+C` to terminate the external process
* Error handling for failed operations

Additional bonus functionality included:

* Detecting changes made to pictures by external applications
* Changing picture read/write permissions
* Copying pictures within the operating system

## Architecture

The project uses an abstraction-based data access design.

### Data Access Layer

The main data access interface is `IDataAccess`.

The project includes implementations for:

* `MemoryAccess` — in-memory data management
* `DatabaseAccess` — persistent data management using SQLite

Entities represented by the data layer include:

* `User`
* `Album`
* `Picture`

This separation allows the application to work with different storage implementations without changing the higher-level application logic.

## Git Workflow

The project was developed using Git as part of the Magshimim development workflow.

The development process included:

* Feature branches
* Bug-fix branches
* Version branches
* Commits throughout development
* Merge requests
* Integration through a shared `develop` branch
* Release versions and tags

## Project Versions

The repository contains development history for multiple releases:

* `v1.0.0`
* `v1.0.1`
* `v1.0.2`
* `v1.0.3`

## Project Context

This project was developed as part of the **Magshimim Cyber Program**, with an emphasis on software development practices, object-oriented design, databases, SQL, version control, debugging, and Windows system programming.
