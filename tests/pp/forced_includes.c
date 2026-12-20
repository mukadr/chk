/* options: -include tests/pp/include/forced_first.h -I tests/pp/include -include forced_second.h */
/* -include files are read before the file, in order, as if #include'd above its first line. */
main_file FIRST
