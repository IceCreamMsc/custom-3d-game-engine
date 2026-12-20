local frame = 0

function start()
    print("TEST: script started")
end

function update(dt)
    frame = frame + 1

    if input.was_pressed("space") then
        print("TEST: pressed at frame " .. frame)
    end
    if input.was_released("space") then
        print("TEST: released at frame " .. frame)
    end

    -- sanity check that the other API still works
    local x, y, z = game.get_position()
    if frame == 1 then
        print("TEST: position", x, y, z)
    end
end
