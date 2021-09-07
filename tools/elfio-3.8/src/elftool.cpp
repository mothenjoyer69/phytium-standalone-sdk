/*
Copyright (C) 2001-2020 by Serge Lamikhov-Center

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
*/

#include <iostream>
#include <string>
#include <vector>
#include "elftool.h"

extern int ElfIoReader(const char *elf_file);
extern int ElfIoDump(const char *elf_file);
int main(int argc, char **argv)
{
    int ret = 1;
    char *elf_file;
    char *option;
    if (argc < 3)
    {
        std::cout << "Usage: ./elftool.bin <function> <file.elf>"<<std::endl;
        std::cout << "      Reader"<<std::endl;
        return ret;
    }

    option = argv[1];
    elf_file = argv[2];
    if (0 == std::string(option).compare("read"))
    {
        ret = ElfIoReader(elf_file);
    }
    else if (0 == std::string(option).compare("dump"))
    {
        ret = ElfIoDump(elf_file);
    }
    else if (0 == std::string(option).compare("merge"))
    {
        std::cout << "merging " << std::endl;
        std::string out_elf(argv[2]);
        std::string master_elf(argv[3]);
        std::vector<std::string> slave_elfs;

        for (int i = 4; i < argc; i++)
        {
            slave_elfs.push_back(std::string(argv[i]));
        }

        ret = ElfIoMerge(master_elf, slave_elfs, out_elf);
    }
    else
    {
        std::cout << "Option not support"<<std::endl;
        return ret;
    }
}
