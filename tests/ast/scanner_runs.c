/* The scanner skips runs of letters, blanks and comment text at once; the column of what follows each must still be right. */
int	tabbed;		int after_tabs;
/* a comment with * and \ and / in it */ int after_comment;
int na\
me_split, after_split;
// a line comment, continued \
still the comment
int after_line_comment;
#if 0
skipped "quote # not a directive" text, and a / alone
#endif
int after_skipped;
int f(void)
{
    return tabbed + after_tabs + after_comment + name_split + after_split + after_line_comment + after_skipped;
}
