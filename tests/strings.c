#import "arklib.h"

ARK_BEGIN

int main () {

	ark_raii (ark_string) s = ark_make_string ("   ARK-TESTS-BIG-STRING-AS-URMON   ").unwrap;
	ark_strtrim (&s);
	printf (ark_strfmt "\n", ark_strarg (s));

	Char* f = ark_strfno (s, '-', 2);
	if (f) printf ("f: %s\n", f);

	return 0;
}
