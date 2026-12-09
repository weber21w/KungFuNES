-- Capture NES work RAM one field at a time.
emu.speedmode("maximum")
local output = assert(io.open(assert(os.getenv("KUNGFU_ATTRACT_CAPTURE")), "wb"))
local fields = assert(tonumber(os.getenv("KUNGFU_CAPTURE_FIELDS")))
for field = 1, fields do
    emu.frameadvance()
    local ram = {}
    for address = 0, 2047 do
        ram[address + 1] = string.char(memory.readbyte(address))
    end
    output:write(table.concat(ram))
end
output:close()
emu.exit()
