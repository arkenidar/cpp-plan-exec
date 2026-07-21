func-def("main","args",code-block{
local-var("line","initial-string");
while(
condition{ bool-not(str-equal($line,"")) },
code-block{
stdio-readline($line);
stdio-writeline(str-upper($line));
}
);
});