# 好友请求功能SQL语句

## 1. 创建好友请求表

CREATE TABLE IF NOT EXISTS friend_requests (
    id INT PRIMARY KEY AUTO_INCREMENT,
    sender_id INT NOT NULL,
    receiver_id INT NOT NULL,
    status ENUM('pending', 'accepted', 'rejected') DEFAULT 'pending',
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
    updated_at DATETIME DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (sender_id) REFERENCES users(id) ON DELETE CASCADE,
    FOREIGN KEY (receiver_id) REFERENCES users(id) ON DELETE CASCADE,
    UNIQUE KEY idx_sender_receiver (sender_id, receiver_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

## 2. 创建索引

-- 注意：如果索引已存在，这些语句会报错
-- 对于旧版本MySQL，建议手动检查索引是否存在后再执行
CREATE INDEX idx_sender_id ON friend_requests(sender_id);
CREATE INDEX idx_receiver_id ON friend_requests(receiver_id);
CREATE INDEX idx_status ON friend_requests(status);

-- 或者使用兼容旧版本MySQL的方式创建索引（推荐）
-- 先检查索引是否存在，不存在才创建
DELIMITER //

CREATE PROCEDURE create_index_if_not_exists()
BEGIN
    -- 检查并创建idx_sender_id索引
    IF NOT EXISTS (SELECT * FROM INFORMATION_SCHEMA.STATISTICS WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'friend_requests' AND INDEX_NAME = 'idx_sender_id') THEN
        CREATE INDEX idx_sender_id ON friend_requests(sender_id);
    END IF;
    
    -- 检查并创建idx_receiver_id索引
    IF NOT EXISTS (SELECT * FROM INFORMATION_SCHEMA.STATISTICS WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'friend_requests' AND INDEX_NAME = 'idx_receiver_id') THEN
        CREATE INDEX idx_receiver_id ON friend_requests(receiver_id);
    END IF;
    
    -- 检查并创建idx_status索引
    IF NOT EXISTS (SELECT * FROM INFORMATION_SCHEMA.STATISTICS WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'friend_requests' AND INDEX_NAME = 'idx_status') THEN
        CREATE INDEX idx_status ON friend_requests(status);
    END IF;
END //

DELIMITER ;

-- 调用存储过程创建索引
CALL create_index_if_not_exists();

-- 删除存储过程（可选）
DROP PROCEDURE IF EXISTS create_index_if_not_exists;

## 3. 测试数据（可选）

-- 插入测试好友请求
INSERT INTO friend_requests (sender_id, receiver_id, status) VALUES
(1, 2, 'pending'),
(3, 1, 'pending'),
(2, 3, 'accepted'),
(1, 4, 'rejected');

## 4. 相关查询示例

-- 查询用户1的待处理好友请求
SELECT fr.*, u.username, u.nickname, u.avatar 
FROM friend_requests fr
JOIN users u ON fr.sender_id = u.id
WHERE fr.receiver_id = 1 AND fr.status = 'pending';

-- 查询用户1发送的好友请求
SELECT fr.*, u.username, u.nickname, u.avatar 
FROM friend_requests fr
JOIN users u ON fr.receiver_id = u.id
WHERE fr.sender_id = 1;

-- 同意好友请求
UPDATE friend_requests SET status = 'accepted' WHERE id = 1;

-- 拒绝好友请求
UPDATE friend_requests SET status = 'rejected' WHERE id = 2;

-- 删除好友请求
DELETE FROM friend_requests WHERE id = 3;