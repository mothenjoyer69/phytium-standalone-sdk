#!/bin/bash
#init global
rw -w 4 0x5a208074 0x0
rw -w 4 0x5a208004 1
rw -w 4 0x5a208000 0x7
sleep 1
rw -w 4 0x5a208000 0x0

rw -w 4 0x5a208080 0x80
rw -w 4 0x5a208000 0x2000010
#rw -w 4 0x5a20804c 0x607f0080
rw -w 4 0x5a20804c 0x20070008
rw -w 4 0x5a208108 0
rw -w 4 0x5a208108 0x0502
#rw -w 4 0x5a208108 0x3102
rw -r 4 0x5a208058

#//bit[0]=1,表明时钟分频完成
rw -w 4 0x5a208010 0x0
rw -w 4 0x5a208008 0x7e7dfa
#rw -w 4 0x5a208008 0x001a1932
rw -w 4 0x5a208010 0x1
rw -w 4 0x5a20802c 0x80200000
rw -r 4 0x5a20802c 
#//bit[31] ==0 完成
echo "400K clock init OK!"
#cmd0
rw -w 4 0x5a20802c 0xa0008000
rw -r 4 0x5a208044 
rw -w 4 0x5a208044 0xffffffff
#//bit[2]==1,命令完成
echo "cmd 0 "
#cmd8
rw -w 4 0x5a208028 0x000001aa
rw -w 4 0x5a20802c 0xa0000148
rw -r 4 0x5a208044 
rw -w 4 0x5a208044 0xffffffff  
rw -r 4 0x5a208030
echo "cmd 8 "
i=0

while [ "$i" -lt 2 ]
do
	#//cmd55
	rw -w 4 0x5a208028 0x0
	rw -w 4 0x5a20802c 0xa0000177
	rw -r 4 0x5a208044 
	rw -w 4 0x5a208044 0xffffffff
	#//bit[2]==1,命令完成
	echo "cmd 55 "
	#acmd41 
	rw -w 4 0x5a208028 0x41ff8000
	rw -w 4 0x5a20802c 0xa0000069
	rw -r 4 0x5a208044 
	rw -w 4 0x5a208044 0xffffffff
	#//bit[2]==1,命令完成
	rw -r 4 0x5a208030
	#// data[31] card busy=1,initialization complete 
	echo "cmd acmd41 "
	let "i=i+1"
	sleep 1
done
#cmd 11
rw -w 4 0x5a208028 0x0
rw -w 4 0x5a20802c 0xb000014b
rw -r 4 0x5a208044 
rw -w 4 0x5a208044 0xffffffff
rw -r 4 0x5a208030
echo "cmd 11 "
rw -w 4 0x5a208108 0x0
rw -w 4 0x5a208074 0x1
rw -w 4 0x5a208108 0x00000502
rw -w 4 0x5a20802c 0x80200000
sleep 1
rw -r 4 0x5a20802c 
rw -r 4 0x5a208048

#cmd 2
rw -w 4 0x5a208028 0x0
rw -w 4 0x5a20802c 0xa00001c2
rw -r 4 0x5a208044 
sleep 1
rw -r 4 0x5a208044 
rw -w 4 0x5a208044 0xffffffff
echo "cmd 2 "

#cmd 3
rw -w 4 0x5a208028 0x0
rw -w 4 0x5a20802c 0xa0000143
rw -r 4 0x5a208044 
rw -w 4 0x5a208044 0xffffffff
var=$(rw -r 4 0x5a208030)
echo "cmd 3 "
var=${var:20:4}

t=`printf "0x%-08s" $var | tr " " "0"`
echo $t
#cmd7
rw -w 4 0x5a208028 $t
rw -w 4 0x5a20802c 0xa0000147
rw -r 4 0x5a208044 
rw -w 4 0x5a208044 0xffffffff
echo "cmd 7 "
#//sd初始化完成
#设置时钟25M
rw -w 4 0x5a208108 0x0
rw -w 4 0x5a208108 0x202
rw -r 4 0x5a208058
#//read bit[1] ==1
rw -w 4 0x5a208010 0x0
if [ -z "$1" ]; then
	echo "use clkdiv=0x080710"
	rw -w 4 0x5a208008 0x080710
else
	rw -w 4 0x5a208008 $1
	echo "use clkdiv --- $1"
	rw -r 4 0x5a208008
fi	
rw -w 4 0x5a208010 0x1
rw -w 4 0x5a20802c 0x80200000
rw -r 4 0x5a20802c 
echo "set clock 25M "

sleep 2
#设置4线宽模式：
#//cmd55
rw -w 4 0x5a208028 $t
rw -w 4 0x5a20802c 0xa0000177
rw -r 4 0x5a208044 
rw -w 4 0x5a208044 0xffffffff
#//bit[2]==1,命令完成
echo "cmd 55 "
rw -w 4 0x5a208018 1
rw -w 4 0x5a208028 0x00000002
rw -w 4 0x5a20802c 0xa0000146
rw -r 4 0x5a208044 
#//直到bit[2]==1,命令完成
rw -w 4 0x5a208044 0xffffffff
rw -r 4 0x5a208048
echo "set 4 width"

#SET BLOCK LENGTH-cmd16--------------
rw -w 4 0x5a208028 0x00000200
rw -w 4 0x5a20802c 0xa0000150
rw -r 4 0x5a208044 
#//直到bit[2]==1,命令完成
rw -w 4 0x5a208044 0xffffffff

echo "set block length"



#设置描述符表，写，首地址：0x234fb02000
#//rw -w 4 0x234fb00000 0x8000002c
rw -w 4 0x234fb00000 0x8000000c
rw -w 4 0x234fb00004 0x0
rw -w 4 0x234fb00008 0x200
rw -w 4 0x234fb0000c 0x0
rw -w 4 0x234fb00010 0x4fb02000
rw -w 4 0x234fb00014 0x23
rw -w 4 0x234fb00018 0x0
rw -w 4 0x234fb0001c 0x0


#写数据物理地址：234f002000 及地址+8K偏移：
rw -w 4 0x234fb02000 0x55555555
rw -w 4 0x234fb02004 0xaaaaaaaa
rw -w 4 0x234fb02008 0xaaaaaaaa
rw -w 4 0x234fb0200c 0xaaaaaaaa
rw -w 4 0x234fb02010 0xaaaaaaaa
rw -w 4 0x234fb02014 0xaaaaaaaa
rw -w 4 0x234fb02018 0xaaaaaaaa
rw -w 4 0x234fb0201c 0xaaaaaaaa
rw -w 4 0x234fb02020 0xaaaaaaaa
rw -w 4 0x234fb02024 0xaaaaaaaa
rw -w 4 0x234fb02028 0xaaaaaaaa
rw -w 4 0x234fb0202c 0xaaaaaaaa
rw -w 4 0x234fb02030 0xaaaaaaaa
rw -w 4 0x234fb02034 0xaaaaaaaa
rw -w 4 0x234fb02038 0xaaaaaaaa
rw -w 4 0x234fb0203c 0xaaaaaaaa
rw -w 4 0x234fb02040 0xaaaaaaaa
rw -w 4 0x234fb02044 0xaaaaaaaa
rw -w 4 0x234fb02048 0xaaaaaaaa
rw -w 4 0x234fb0204c 0xaaaaaaaa
rw -w 4 0x234fb02050 0xaaaaaaaa
rw -w 4 0x234fb02054 0xaaaaaaaa
rw -w 4 0x234fb02058 0xaaaaaaaa
rw -w 4 0x234fb0205c 0xaaaaaaaa
rw -w 4 0x234fb02060 0xaaaaaaaa
rw -w 4 0x234fb02064 0xaaaaaaaa
rw -w 4 0x234fb02068 0x55555555



#//10）设置写描述符地址：
rw -w 4 0x5a208088 0x4fb00000
rw -w 4 0x5a20808c 0x23
rw -w 4 0x5a208020 0x200
#从控制器写cmd24
#//rw -w 4 0x5a208028 0x0 block=0
rw -w 4 0x5a208028 0x0
rw -w 4 0x5a20802c 0xa0000758
rw -r 4 0x5a208044 
i=0

while [ "$i" -lt 3 ]
do
	rw -r 4 0x5a208048 
	rw -r 4 0x5a208090 
	let "i=i+1"
	sleep 1
done
rw -r 4 0x5a208044 
rw -r 4 0x5a208048 
rw -w 4 0x5a208044 0xffffffff
#//直到bit[2]==1,命令完成,直到bit[3]==1,数据传输完成
echo "cmd 24 write"

<<CMD_25
从控制器写cmd25
//rw -w 4 0x5a208028 98304 block=98304
rw -w 4 0x5a208028 0x01da3df5
rw -w 4 0x5a20802c 0xa0001759
rw -r 4 0x5a208044 
rw -w 4 0x5a208044 0xffffffff
//直到bit[2]==1,命令完成,直到bit[3]==1,数据传输完成

CMD_25

#设置读描述符表：描述符表基地址addr:234f000000
#//rw -w 4 0x234fb00000 0x8000002c
rw -w 4 0x234fb00000 0x8000000c
rw -w 4 0x234fb00004 0x0
rw -w 4 0x234fb00008 0x200
rw -w 4 0x234fb0000c 0x0
rw -w 4 0x234fb00010 0x4fb01000
rw -w 4 0x234fb00014 0x23
rw -w 4 0x234fb00018 0x0
rw -w 4 0x234fb0001c 0x0

#//10）设置读描述符地址：
rw -w 4 0x5a208088 0x4fb00000
rw -w 4 0x5a20808c 0x23
rw -w 4 0x5a208020 0x200

rw -w 4 0x234fb01000 0
rw -w 4 0x234fb01004 0
rw -w 4 0x234fb01008 0
rw -w 4 0x234fb0100c 0
rw -w 4 0x234fb01010 0
rw -w 4 0x234fb01014 0
rw -w 4 0x234fb01018 0
rw -w 4 0x234fb0101c 0
rw -w 4 0x234fb01020 0
rw -w 4 0x234fb01024 0
rw -w 4 0x234fb01028 0
rw -w 4 0x234fb0102c 0
rw -w 4 0x234fb01030 0
rw -w 4 0x234fb01034 0
rw -w 4 0x234fb01038 0
rw -w 4 0x234fb0103c 0
rw -w 4 0x234fb01040 0
rw -w 4 0x234fb01044 0
rw -w 4 0x234fb01048 0

<<read
#从控制器读：发送cmd17:
#//rw -w 4 0x5a208028 0x0
rw -w 4 0x5a208028 0x0
rw -w 4 0x5a20802c 0xa0000351
rw -r 4 0x5a208044 
i=0

while [ "$i" -lt 5 ]
do
	rw -r 4 0x5a208048 
	rw -r 4 0x5a208090 
	let "i=i+1"
	sleep 1
done
sleep 1
rw -r 4 0x5a208044 

rw -w 4 0x5a208044 0xffffffff
#//直到bit[2]==1,命令完成,直到bit[3]==1,数据传输完成
echo "cmd17 read status"

rw -r 4 0x234fb01000 30

read
