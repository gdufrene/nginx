
#include <ngx_config.h>
#include <ngx_core.h>
#include <ngx_http.h>

static ngx_int_t ngx_http_ffm_handler(ngx_http_request_t *r);
static ngx_int_t ngx_http_ffm_init(ngx_conf_t *cf);

ngx_int_t  (*java_handler)(ngx_http_request_t *r) = NULL;

//  NGX_CONF_FLAG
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
    if (java_handler == NULL) {
        return NGX_DECLINED;
    }
    
    return java_handler(r);
}

void
ngx_chain_end(ngx_chain_t *chain)
{
    chain->next = NULL;
    chain->buf->last_buf = 1;
    chain->buf->last_in_chain = 1;
}
