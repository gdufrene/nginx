
#include <ngx_config.h>
#include <ngx_core.h>
#include <ngx_http.h>


static ngx_int_t ngx_http_ffm_handler(ngx_http_request_t *r);
static ngx_int_t ngx_http_ffm_init(ngx_conf_t *cf);

static ngx_command_t  ngx_ffm_commands[] = {
      ngx_null_command
};

static ngx_http_module_t  ngx_http_ffm_module_ctx = {
    NULL,                     /* preconfiguration */
    ngx_http_ffm_init,        /* postconfiguration */

    NULL,                     /* create main configuration */
    NULL,                     /* init main configuration */

    NULL,                     /* create server configuration */
    NULL,                     /* merge server configuration */

    NULL,                     /* create location configuration */
    NULL                      /* merge location configuration */
};

ngx_module_t  ngx_ffm_module = {
    NGX_MODULE_V1,
    &ngx_http_ffm_module_ctx,              /* module context */
    ngx_ffm_commands,                      /* module directives */
    NGX_HTTP_MODULE,                       /* module type */
    NULL,                                  /* init master */
    NULL,                                  /* init module */
    NULL,                                  /* init process */
    NULL,                                  /* init thread */
    NULL,                                  /* exit thread */
    NULL,                                  /* exit process */
    NULL,                                  /* exit master */
    NGX_MODULE_V1_PADDING
};

static ngx_int_t
ngx_http_ffm_init(ngx_conf_t *cf)
{
    ngx_http_handler_pt        *h;
    ngx_http_core_main_conf_t  *cmcf;

    cmcf = ngx_http_conf_get_module_main_conf(cf, ngx_http_core_module);

    h = ngx_array_push(&cmcf->phases[NGX_HTTP_CONTENT_PHASE].handlers);
    if (h == NULL) {
        return NGX_ERROR;
    }

    *h = ngx_http_ffm_handler;
    
    ngx_log_error(NGX_LOG_NOTICE, cf->log, 0, "(ngx_ffm_init) ok.");
    return NGX_OK;
}

static ngx_int_t 
ngx_http_ffm_handler(ngx_http_request_t *r)
{
	ngx_int_t     rc;
    ngx_buf_t    *b;
    ngx_chain_t   out;
    
    rc = ngx_http_discard_request_body(r);
    if (rc != NGX_OK) {
        return rc;
    }
    
    /* send headers */
    r->headers_out.status = NGX_HTTP_OK;
    r->headers_out.content_length_n = 14;
    r->headers_out.last_modified_time = ngx_time();
    rc = ngx_http_send_header(r);
    if (rc == NGX_ERROR || rc > NGX_OK || r->header_only) {
        return rc;
    }
    
    /* send body */
    b = ngx_calloc_buf(r->pool);
    if (b == NULL) {
        return NGX_ERROR;
    }

    b->last_buf = (r == r->main) ? 1 : 0;
    b->last_in_chain = 1;
    b->memory = 1;
    b->pos = (u_char *) "hello devoxx !";
    b->last = b->pos + 14;

    out.buf = b;
    out.next = NULL;

    return ngx_http_output_filter(r, &out);
}
