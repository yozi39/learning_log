# -*- coding: utf-8 -*-
"""Post-process raw extraction: -16 already applied; now fix digit/symbol chars
and keep only meaningful lines."""
p = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\problem_statement.txt"
lines = open(p, encoding="utf-8", errors="replace").read().split("\n")

sub = str.maketrans({
    "7": "T", "3": "P", "2": "O", "0": "M", "1": "N", "5": "R",
    "6": "S", "8": "U", "9": "V",
    "'": "D", "(": "E", ")": "F", ",": "I", ":": "W", ";": "X",
    "&": "C", "$": "A", "%": "B", "\\": "Y", "[": "X", "]": "Z",
    "+": "Y", "=": "Z", "*": "H", "-": "J", ".": "K", "/": "L",
    "?": "Q", "!": "G",
})

out = []
for l in lines:
    l2 = l.translate(sub).strip()
    if len(l2) > 25 and sum(c.isalpha() for c in l2) >= 10:
        out.append(l2)

open(r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\statement_clean.txt",
     "w", encoding="utf-8").write("\n".join(out))
print("lines:", len(out))
