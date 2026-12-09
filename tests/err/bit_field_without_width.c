/* expect: expected expression, found ';' */
/* a ':' in a member must be followed by the width */
struct Flags {
    unsigned ready : ;
};
