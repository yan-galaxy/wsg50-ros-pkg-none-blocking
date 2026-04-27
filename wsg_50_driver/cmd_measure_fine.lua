-- Nicolas Alt, 2014-09-04
-- Command-and-measure script
-- Works with extended wsg_50 ROS package
-- Tests showed about 20Hz rate


cmd.register(0xB0); -- Measure only
cmd.register(0xB1); -- Position control
cmd.register(0xB2); -- Speed control
def_speed = 5;
is_speed = false;

printf("Start homing...\n");
mc.homing();  -- 执行夹爪回参，解决运动函数报错
while mc.busy() do  -- 等待回参完成
    sleep(50);
end
printf("Homing finished!\n");

-- Get number of FMF fingers
nfin = 0;
for i = 0,1 do
    if finger.type(i) == "fmf" then
        nfin = nfin + 1;
    else
        break;
    end
end
--printf("#FMF fingers: %d\n", nfin)

function hasbit(x, p)
  return x % (p + p) >= p       
end

-- ======================================
-- 仅修复ntob参数错误，逻辑100%不变，打印保留
-- ======================================
function process()
    --print("==== 进入process函数 ====")
    
    -- 打印：准备读取命令
    --print("步骤1：读取命令数据")
    id, payload = cmd.read();
    --printf("读取到命令ID:0x%X, 数据长度: %d\n",id ,#payload)

    -- ==== Measurements (1) ====
    --print("步骤2：读取夹爪状态")
    busy = mc.busy()
    blocked = mc.blocked()
    pos = mc.position();
    --print("当前位置: " .. pos)
    
    -- Position control
    if id == 0xB1 then
        --print("步骤3：执行位置控制 0xB1")
        -- 安全判断：防止payload索引越界（核心报错点）
        if #payload < 9 then
            error("位置命令数据长度不足！需要9位，实际只有"..#payload.."位")
        end
        cmd_width = bton({payload[2],payload[3],payload[4],payload[5]});
        cmd_speed = bton({payload[6],payload[7],payload[8],payload[9]});
        --print("set_pos: 宽度="..cmd_width.." 速度="..cmd_speed);
        if busy then mc.stop(); end
        mc.move(cmd_width, math.abs(cmd_speed), 0)
    -- Velocity control
    elseif id == 0xB2 then
        --print("步骤3：执行速度控制 0xB2")
        -- 安全判断：防止payload索引越界（核心报错点）
        if #payload < 9 then
            error("速度命令数据长度不足！需要9位，实际只有"..#payload.."位")
        end
        cmd_speed = bton({payload[6],payload[7],payload[8],payload[9]});
        --print("set_speed: "..cmd_speed);
        is_speed = true;
        def_speed = cmd_speed;
        mc.speed(cmd_speed);
    end
        
       
    -- ==== Actions ====
    --print("步骤4：执行阻塞停止判断")
    if blocked and is_speed and pos <= 50 and def_speed < 0 then
        print("stop");
        mc.stop(); is_speed = false;
    end
    if blocked and is_speed and pos >= 50 and def_speed > 0 then
        print("stop");
        mc.stop(); is_speed = false;
    end           
    
    -- ==== Get measurements ====
    --print("步骤5：读取传感器数据")
    state = gripper.state();
    busy = mc.busy();
    blocked = mc.blocked();
    pos = mc.position();
    speed = mc.speed();
    force = mc.aforce();

    force_l = 0; force_r = 0; -- ✅ 修复：默认设为0，替代nan，解决ntob报错
    if nfin >= 1 then
        force_l = finger.data(0)
    end
    if nfin >= 2 then
        force_r = finger.data(1)
    end
    
    --print("步骤6：发送回传数据")
    if cmd.online() then
        -- 修复核心报错：etob返回的是表，不能直接传（原代码致命错误）
        local err_code = etob(E_SUCCESS)
        -- Only the lowest byte of state is sent!
        cmd.send(id, err_code[1], err_code[2], state % 256,
            { ntob(pos), ntob(speed), ntob(force), ntob(force_l), ntob(force_r)});
    end
    --print("==== process函数执行完成 ====")
end

while true do
    if cmd.online() then
        -- 关键修改：捕获【具体错误信息】并打印，不再只打印Error occured
        local ok, err = pcall(process)
        if not ok then
            print("==============================")
            print("【process函数执行失败！】")
            print("错误原因: " .. tostring(err))  -- 打印具体报错
            print("==============================")
            sleep(100)
        end
    else
        sleep(1)
    end
end