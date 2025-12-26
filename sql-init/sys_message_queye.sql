create table kh_love.sys_message_queue
(
    id     bigint                             not null comment 'queue id'
        primary key,
    c_time datetime default CURRENT_TIMESTAMP not null comment '建立時間',
    u_time datetime default CURRENT_TIMESTAMP null on update CURRENT_TIMESTAMP comment '更新時間'
) comment 'message queue' collate = utf8mb4_general_ci;

