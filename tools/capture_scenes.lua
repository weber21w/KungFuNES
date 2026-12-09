-- Boot the original ROM and capture the two scenes from its own dispatch loop.
emu.speedmode("maximum")
local scene = assert(os.getenv("KUNGFU_SCENE"))
local rescue = scene == "rescue3"
assert(rescue or scene == "ending")
local crop_y, height = 72, 152
if rescue then crop_y, height = 48, 176 end
local output = assert(io.open(assert(os.getenv("KUNGFU_SCENE_CAPTURE")), "wb"))
local read, write = memory.readbyte, memory.writebyte
local playing, first_field
local laugh = 0

-- $8522 loads the selected player's floor before building the stage.
memory.registerexec(0x8522, function()
    if not first_field then write(0x58, rescue and 1 or 4) end
end)
memory.registerwrite(0xfd, function()
    if memory.getregister("pc") == 0x899e and read(0xfd) == 0x10 then laugh = 1 end
end)

local function capture()
    local pixels = gui.gdscreenshot()
    assert(#pixels == 11 + 256 * 240 * 4, "Unexpected FCEUX screenshot format")
    local begin = 12 + crop_y * 256 * 4
    output:write(pixels:sub(begin, begin + height * 256 * 4 - 1))
    local bytes = {string.char(read(0x51), read(0x60), read(0x50), read(0x49),
                               read(0x03a0), laugh)}
    for address = 0x218, 0x27f do
        bytes[#bytes + 1] = string.char(read(address))
    end
    output:write(table.concat(bytes))
end

for field = 0, 4000 do
    local mode = read(0x51)
    if mode == 1 then playing = true end
    if not playing and field >= 40 then joypad.set(1, {start = true}) end
    if not first_field and mode == 2 then
        if rescue then
            -- Finish floor two at the slow-clock wrap. $8C3C advances
            -- the floor and selects Mode 5 from the original rules.
            if read(0x20) == 0 then
                write(0x51, 3)
                write(0x60, 5)
                write(0x38, 0)
                write(0x39, 0)
                write(0x053b, 0)
            end
        else
            -- Let the NES walk and scroll the full fifth-floor map.
            -- Clear actors so no particular winning input recording is needed.
            joypad.set(1, {left = true})
            write(0x04a6, 35)
            for slot = 0, 3 do
                write(0x80 + slot, 0)
                write(0x03ec + slot, 0)
            end
            if read(0x65) == 0 then
                write(0x85, 0)
                write(0x8c, 0)
                write(0x04a5, 255)
            end
        end
    end
    laugh = 0
    emu.frameadvance()
    mode = read(0x51)
    local phase = read(0x60)
    if not first_field and (rescue and mode == 5 or not rescue and phase == 6) then
        first_field = field
    end
    if first_field then
        capture()
        if mode == 1 then
            output:close()
            emu.exit()
            return
        end
        if not rescue then
            -- The port composites the new OAM over the camera position
            -- shown by this field, including the left edge of the pan.
            if field == first_field then emu.setrenderplanes(false, true) end
            if phase == 7 then emu.setrenderplanes(true, true) end
        end
    end
end
error("The NES did not complete the " .. scene .. " scene")
