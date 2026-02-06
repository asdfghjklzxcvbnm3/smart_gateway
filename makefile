log_hed := thirdparty/log/log.h thirdparty/log/log.c

log :test/log.c $(log_hed) 
	 - gcc $^ -o $@
	 -./$@
	 -rm $@