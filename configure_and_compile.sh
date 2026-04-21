#!/bin/sh
./auto/configure --add-module=src/ngx_ffm_module --with-http_ssl_module --with-http_v2_module --with-http_v3_module
make -j8
