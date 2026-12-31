"""compiler.py: the command line for one source file. Version and extra flags come from config/usa/files.json"""
from paths import COMPILERS, ROOT

INCLUDE = str(ROOT / "include")
COMMON = ["-c", "-proc", "arm946e", "-interworking", "-nostdinc", "-enum", "int", "-char", "signed", "-w", "off", "-w", "illpragmas",
          "-i", INCLUDE, "-I-", "-i", INCLUDE]


def command(entry, src, obj):
    flags = entry["flags"]
    # headers of a library's own project are searched before include/
    first = [x for i, f in enumerate(flags) if f == "-i" for x in flags[i:i + 2]]
    return [str(COMPILERS / entry["build"] / "mwccarm.exe"), *first, *COMMON, "-O4,p", *flags, "-o", str(obj), str(src)]
