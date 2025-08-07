CREATE TABLE users (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    email VARCHAR(100) UNIQUE,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

INSERT INTO users (name, email) VALUES 
    ('A', 'A@mail.com'),
    ('B', 'B@yandex.ru')
ON CONFLICT (email) DO NOTHING;

-- SELECT 'Database initialized successfully!' as message;