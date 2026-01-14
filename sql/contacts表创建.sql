# 联系人表创建SQL语句

## 1. 创建联系人表

CREATE TABLE IF NOT EXISTS contacts (
    id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT NOT NULL,
    contact_user_id INT NOT NULL,
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    FOREIGN KEY (contact_user_id) REFERENCES users(id) ON DELETE CASCADE,
    UNIQUE KEY idx_user_contact (user_id, contact_user_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

## 2. 创建索引

CREATE INDEX idx_user_id ON contacts(user_id);
CREATE INDEX idx_contact_user_id ON contacts(contact_user_id);
CREATE INDEX idx_created_at ON contacts(created_at);

## 3. 相关查询示例

-- 查询用户1的联系人列表
SELECT u.id, u.username, u.nickname, u.avatar 
FROM users u 
INNER JOIN contacts c ON u.id = c.contact_user_id 
WHERE c.user_id = 1 
ORDER BY c.created_at DESC;

-- 查询用户1和用户2是否是联系人
SELECT COUNT(*) FROM contacts 
WHERE (user_id = 1 AND contact_user_id = 2) OR (user_id = 2 AND contact_user_id = 1);

-- 删除用户1和用户2之间的联系人关系
DELETE FROM contacts 
WHERE (user_id = 1 AND contact_user_id = 2) OR (user_id = 2 AND contact_user_id = 1);