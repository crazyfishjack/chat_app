# 消息表创建SQL语句

## 1. 创建消息表

CREATE TABLE IF NOT EXISTS messages (
    id INT PRIMARY KEY AUTO_INCREMENT,
    sender_id INT NOT NULL,
    receiver_id INT NOT NULL,
    content TEXT NOT NULL,
    type VARCHAR(20) NOT NULL DEFAULT 'text',
    status VARCHAR(20) NOT NULL DEFAULT 'sent',
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
    updated_at DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (sender_id) REFERENCES users(id) ON DELETE CASCADE,
    FOREIGN KEY (receiver_id) REFERENCES users(id) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

## 2. 创建索引

CREATE INDEX idx_sender_id ON messages(sender_id);
CREATE INDEX idx_receiver_id ON messages(receiver_id);
CREATE INDEX idx_created_at ON messages(created_at);
CREATE INDEX idx_type ON messages(type);
CREATE INDEX idx_status ON messages(status);
CREATE INDEX idx_sender_receiver ON messages(sender_id, receiver_id);
CREATE INDEX idx_receiver_sender ON messages(receiver_id, sender_id);

## 3. 相关查询示例

-- 查询用户1和用户2之间的聊天记录（最近50条）
SELECT m.*, 
       us.username AS sender_username, us.nickname AS sender_nickname, us.avatar AS sender_avatar,
       ur.username AS receiver_username, ur.nickname AS receiver_nickname, ur.avatar AS receiver_avatar
FROM messages m
JOIN users us ON m.sender_id = us.id
JOIN users ur ON m.receiver_id = ur.id
WHERE (m.sender_id = 1 AND m.receiver_id = 2) OR (m.sender_id = 2 AND m.receiver_id = 1)
ORDER BY m.created_at ASC
LIMIT 50;

-- 查询用户1的未读消息
SELECT m.*, 
       us.username AS sender_username, us.nickname AS sender_nickname, us.avatar AS sender_avatar
FROM messages m
JOIN users us ON m.sender_id = us.id
WHERE m.receiver_id = 1 AND m.status != 'read'
ORDER BY m.created_at ASC;

-- 发送一条消息
INSERT INTO messages (sender_id, receiver_id, content, type, status) 
VALUES (1, 2, 'Hello, world!', 'text', 'sent');

-- 更新消息状态为已读
UPDATE messages SET status = 'read' WHERE id = 1;

-- 更新多条消息状态为已读
UPDATE messages SET status = 'read' WHERE receiver_id = 1 AND sender_id = 2 AND status != 'read';

-- 删除用户1和用户2之间的聊天记录
DELETE FROM messages 
WHERE (sender_id = 1 AND receiver_id = 2) OR (sender_id = 2 AND receiver_id = 1);
