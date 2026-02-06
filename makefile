log_hed := thirdparty/log/log.h thirdparty/log/log.c

log :test/make_test/log.c $(log_hed) 
	 - gcc $^ -o $@ -I thirdparty
	 -./$@
	 -rm $@

cJson_hed := thirdparty/cJson/cJson.h thirdparty/cJson/cJson.c
cJson_test :test/cJson_test.c $(cJson_hed) $(log_hed)
	 - gcc $^ -o $@ -I thirdparty/cJson  -Ithirdparty/log
	 -./$@
	 -rm $@
