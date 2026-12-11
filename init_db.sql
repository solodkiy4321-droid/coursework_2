CREATE TABLE IF NOT EXISTS users (
    id SERIAL PRIMARY KEY,
    login VARCHAR(50) UNIQUE NOT NULL,
    password VARCHAR(100) NOT NULL,
    role VARCHAR(20) NOT NULL CHECK (role IN ('admin', 'user'))
);

CREATE TABLE IF NOT EXISTS students (
    id SERIAL PRIMARY KEY,
    full_name VARCHAR(150) NOT NULL,
    group_name VARCHAR(20) NOT NULL,
    average_score NUMERIC(5, 2) NOT NULL CHECK (average_score >= 0 AND average_score <= 100)
);

CREATE TABLE IF NOT EXISTS disciplines (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) UNIQUE NOT NULL
);

CREATE TABLE IF NOT EXISTS enrollments (
    student_id INT REFERENCES students(id) ON DELETE CASCADE,
    discipline_id INT REFERENCES disciplines(id) ON DELETE CASCADE,
    PRIMARY KEY (student_id, discipline_id)
);

INSERT INTO users (login, password, role) VALUES 
('admin', 'admin', 'admin'), 
('user', 'user', 'user')
ON CONFLICT (login) DO NOTHING;

INSERT INTO disciplines (id, name) VALUES 
(1, 'Математика'), 
(2, 'Физика'), 
(3, 'Программирование'), 
(4, 'Английский язык'), 
(5, 'Базы данных')
ON CONFLICT (id) DO NOTHING;
