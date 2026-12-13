# Travel Habeba

Desktop application built with Qt (C++) and MySQL to manage travel bookings, trips, customers, and related records.

## Main Modules
- Booking, customer, employee, and payment management (`booking`, `customer`, `employee`, `payment`, `person`, `systemmanager`)
- Trip handling including general trips, Hajj/Umrah trips, and leisure trips (`trip`, `hajjumratrip`, `leisuretrip`)
- User interface built with Qt Designer (`widget.ui`, `widget.cpp`, `habeba.h`, `main.cpp`)
- Build configuration via `CMakeLists.txt`

## Database Setup
1. Open MySQL and run the SQL script from `database.sql.txt` (or `database.sql`) to create the `travelhabeba` database, tables, relations, and initial data.
2. Make sure the MySQL service is running and your database connection details match your local setup.

## Running the Project
1. Open `CMakeLists.txt` in Qt Creator.
2. Configure the Qt kit, build the project, and run the application.
