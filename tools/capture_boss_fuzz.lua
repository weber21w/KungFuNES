-- Replay the approach, then replace the pad before native button-latch masking.
emu.speedmode("maximum")
local output = assert(io.open(assert(os.getenv("KUNGFU_FUZZ_RAM")), "wb"))
local input = assert(io.open(assert(os.getenv("KUNGFU_FUZZ_INPUT")), "rb"))
local masks = input:read("*all")
input:close()
local first = assert(tonumber(os.getenv("KUNGFU_FUZZ_START")))
local sustain = os.getenv("KUNGFU_FUZZ_SUSTAIN") == "1"
local floor = assert(tonumber(os.getenv("KUNGFU_FUZZ_FLOOR")))
local field = 0
local read, write = memory.readbyte, memory.writebyte
memory.registerexec(0x8791, function()
    if field >= first then
        assert(read(0x5f) == floor and read(0x537) == 0, "Fuzz left its selected floor")
        -- Restore before processing. Post-hit HP and hit reactions stay observable.
        write(0x4a6, 48)
        if sustain and read(0x85) ~= 0 and read(0x4a5) < 128 then
            write(0x4a5, 48)
        end
    end
end)
memory.registerexec(0x9010, function()
    local tick = field - first + 1
    if memory.getregister("x") == 0 and tick >= 1 and tick <= #masks then
        memory.setregister("a", string.byte(masks, tick))
    end
end)
for tick = 0, first + #masks - 1 do
    field = tick
    emu.frameadvance()
    local bytes = {}
    for address = 0, 2047 do bytes[address + 1] = string.char(read(address)) end
    output:write(table.concat(bytes))
    if field >= first and read(0x51) ~= 2 then break end
end
output:close()
emu.exit()
