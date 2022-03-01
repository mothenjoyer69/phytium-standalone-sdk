'''
Copyright : (C) 2022 Phytium Information Technology, Inc. 
All Rights Reserved.
 
This program is OPEN SOURCE software: you can redistribute it and/or modify it  
under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
either version 1.0 of the License, or (at your option) any later version. 
 
This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
See the Phytium Public License for more details. 
 

FilePath: test_cases.py
Date: 2022-02-10 14:53:45
LastEditTime: 2022-02-18 09:26:08
Description:  This files is for 

Modify History: 
 Ver   Who        Date         Changes
----- ------     --------    --------------------------------------
'''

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