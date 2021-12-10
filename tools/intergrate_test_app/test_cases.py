def test_md(dut):
    dut.write(b'\r\n\r')
    dut.write(b'md\r')
    dut.expect(b'md')

def test_version(dut):
    dut.write(b'\r\n\r')
    dut.write(b'version\r')
    dut.expect(b'================ Baremetal Letter Shell================')

def test_sleep(dut):
    dut.write(b'\r\n\r')
    dut.write(b'sleep\r')   
    dut.expect(b'sleep for num of seconds')