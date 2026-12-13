CREATE DATABASE IF NOT EXISTS travelhabeba
CHARACTER SET utf8mb4
COLLATE utf8mb4_unicode_ci;

USE travelhabeba;

SET FOREIGN_KEY_CHECKS = 0;

DROP TABLE IF EXISTS reservations;
DROP TABLE IF EXISTS packages;
DROP TABLE IF EXISTS hotels;
DROP TABLE IF EXISTS customers;
DROP TABLE IF EXISTS booking_statuses;

SET FOREIGN_KEY_CHECKS = 1;

-- 1. جدول حالات الحجز
CREATE TABLE booking_statuses (
    id INT AUTO_INCREMENT PRIMARY KEY,
    status_code VARCHAR(30) NOT NULL UNIQUE,
    status_label_ar VARCHAR(60) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 2. جدول الباقات والرحلات والأسعار
CREATE TABLE packages (
    id INT AUTO_INCREMENT PRIMARY KEY,
    category VARCHAR(50) NOT NULL,
    title VARCHAR(255) NOT NULL,
    destination VARCHAR(255) NOT NULL,
    duration_days INT NOT NULL DEFAULT 1,
    unit_price DOUBLE NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 3. جدول الفنادق
CREATE TABLE hotels (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(150) NOT NULL,
    city VARCHAR(100) NOT NULL,
    stars INT NOT NULL DEFAULT 3,
    price_per_night DOUBLE NOT NULL DEFAULT 0.0
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 4. جدول العملاء
CREATE TABLE customers (
    id INT AUTO_INCREMENT PRIMARY KEY,
    full_name VARCHAR(255) NOT NULL,
    phone VARCHAR(100) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- 5. جدول الحجوزات الرئيسي
CREATE TABLE reservations (
    id INT AUTO_INCREMENT PRIMARY KEY,
    category VARCHAR(50) NOT NULL,
    customer_id INT NULL,
    customer_name VARCHAR(255) NOT NULL,
    customer_phone VARCHAR(100) NOT NULL,
    package_id INT NOT NULL,
    package_title VARCHAR(255) NOT NULL,
    hotel_id INT NULL,
    status_id INT NOT NULL DEFAULT 1,
    detail1 VARCHAR(255) NOT NULL,
    detail2 VARCHAR(255) NOT NULL,
    travelers INT NOT NULL DEFAULT 1,
    unit_price DOUBLE NOT NULL,
    total_price DOUBLE NOT NULL,
    booking_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT fk_res_package FOREIGN KEY (package_id) REFERENCES packages(id) ON DELETE RESTRICT ON UPDATE CASCADE,
    CONSTRAINT fk_res_hotel FOREIGN KEY (hotel_id) REFERENCES hotels(id) ON DELETE SET NULL ON UPDATE CASCADE,
    CONSTRAINT fk_res_status FOREIGN KEY (status_id) REFERENCES booking_statuses(id) ON DELETE RESTRICT ON UPDATE CASCADE,
    CONSTRAINT fk_res_customer FOREIGN KEY (customer_id) REFERENCES customers(id) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- بيانات أولية لحالات الحجز
INSERT INTO booking_statuses (status_code, status_label_ar) VALUES
('PENDING', 'قيد المراجعة'),
('CONFIRMED', 'مؤكد'),
('CANCELLED', 'ملغي'),
('COMPLETED', 'مكتمل');

-- بيانات أولية للباقات والرحلات والأسعار
INSERT INTO packages (category, title, destination, duration_days, unit_price) VALUES
('hajj_umrah', 'عمرة المولد النبوي (10 أيام)', 'مكة والمدينة', 10, 34000.0),
('hajj_umrah', 'عمرة رمضان (14 يوم)', 'مكة والمدينة', 14, 48000.0),
('hajj_umrah', 'برنامج الحج الاقتصادي', 'مكة والمشاعر', 14, 185000.0),
('tourism', 'رحلة شرم الشيخ (4 أيام)', 'شرم الشيخ', 4, 6500.0),
('tourism', 'رحلة الأقصر وأسوان', 'الأقصر وأسوان', 5, 9200.0),
('tourism', 'رحلة دهب', 'دهب', 3, 4800.0);

-- بيانات أولية للفنادق
INSERT INTO hotels (name, city, stars, price_per_night) VALUES
('أبراج الصفوة', 'مكة المكرمة', 5, 6500.0),
('فندق المدينة المنورة', 'المدينة المنورة', 4, 3800.0),
('منتجع إطلالة البحر', 'شرم الشيخ', 4, 2200.0),
('فندق النيل الذهبي', 'الأقصر', 4, 1950.0);

-- بيانات أولية للعملاء
INSERT INTO customers (full_name, phone) VALUES
('سارة أحمد', '01012345678'),
('محمد علي', '01198765432');

-- بيانات أولية للحجوزات
INSERT INTO reservations (category, customer_id, customer_name, customer_phone, package_id, package_title, hotel_id, status_id, detail1, detail2, travelers, unit_price, total_price) VALUES
('hajj_umrah', 1, 'سارة أحمد', '01012345678', 2, 'عمرة رمضان (14 يوم)', 1, 2, 'عمرة', '5 نجوم', 2, 48000.0, 96000.0),
('tourism', 2, 'محمد علي', '01198765432', 4, 'رحلة شرم الشيخ (4 أيام)', 3, 1, 'طيران', 'شامل كلي', 3, 6500.0, 19500.0);
