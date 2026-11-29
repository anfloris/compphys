#ifdef __DEBUG__
		printf ("\nDEBUG: I=%.10lf, I_prev=%.10lf, h=%.10lf, sumfn=%.10lf, i=%d, n=%d", I, I_prev, h, sumfn, i, n);
#endif

 * For Debugging compile with: gcc -o integrate -lm -D__DEBUG__ integrate.c
