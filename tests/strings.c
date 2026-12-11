#import "arklib.h"

ARK_BEGIN

int main () {

	ark_raii (ark_string) s = ark_make_string ("   ARK-TESTS-BIG-STRING-AS-URMON   ").unwrap;
	ark_strtrim (&s);
	// $catch (ark_print (s), f, { ark_dump_fault (f); });

	Char* f = ark_strfno (s, '-', 2);
	if (f) printf ("f: %.*s\n", 4, f);


	return 0;
}
