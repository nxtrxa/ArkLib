#import "arklib.h"

ARK_BEGIN

int main () {
	(u0) ark_printn ("answer", 42, true, 2.5, nullptr, -47); // answer 42 true 2.5 nullptr
	(u0) ark_printfn ("{:>600}|{:010.3f}|{:#X}", "name", 3.14159, 255);
	(u0) ark_printfn ("{1} {0} {1}", "a", "b"); // b a b
	(u0) ark_printfn ("{{literal}} {}", 7);		// {literal} 7

	ark_string_view sv = ark_make_string_view ("S T R I N G - V I E W");
	// ark_string		s  = ark_make_string ("S T R I N G").unwrap;

	WCString ws = L"Texto em UTF-16: C11 🚀";

	(u0) ark_printfn ("{:>10} {}", -470000, 32);
	(u0) ark_printfn ("{0} {1} | {0} {1}", sv, 14);
	char buf[32];
	(u0) ark_snprintfn (buf, sizeof buf, "{:X}", 160);
	sz written = $catch (ark_printn (ws), f, { (u0) ark_eprintfn ("{} : {} - {}", f->_func, f->_to_str, f->_msg); });
	(u0) ark_printn (written);
	ark_class_darray_unwrap (i32, da);

	ark_darray_static_vpush_back (da, 1, 2, 3, 4, 5, 6);
	$foreach (e $in_darray (da)) {
		(u0) ark_print (*e);
	}
}
