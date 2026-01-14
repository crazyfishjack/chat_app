# 用户表创建SQL语句

## 1. 创建用户表

CREATE TABLE IF NOT EXISTS users (
    id INT PRIMARY KEY AUTO_INCREMENT,
    username VARCHAR(50) UNIQUE NOT NULL,
    password VARCHAR(100) NOT NULL,
    nickname VARCHAR(50) NOT NULL,
    avatar VARCHAR(200) DEFAULT '',
    status TINYINT DEFAULT 1,
    last_login_at DATETIME DEFAULT NULL,
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
    updated_at DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

## 2. 创建索引

CREATE INDEX idx_username ON users(username);
CREATE INDEX idx_status ON users(status);
CREATE INDEX idx_created_at ON users(created_at);

## 3. 测试数据

-- 插入测试用户
INSERT INTO users (username, password, nickname) VALUES
('user1', 'e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855', '用户1'),
('user2', 'e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855', '用户2'),
('user3', 'e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855', '用户3');

## 4. 相关查询示例

-- 查询用户信息
SELECT id, username, nickname, avatar FROM users WHERE username = 'user1' AND status = 1;

-- 更新用户信息
UPDATE users SET nickname = '新昵称', avatar = 'avatar.jpg' WHERE id = 1;

-- 更新用户最后登录时间
UPDATE users SET last_login_at = NOW() WHERE id = 1;

-- 删除用户
UPDATE users SET status = 0 WHERE id = 1;
