#ifndef HTF_SOCKET_H
#define HTF_SOCKET_H

void wait_for_hypr_env(const char **runtime_dir_out, const char **hypr_sig_out);
int  connect_to_hypr_socket(const char *runtime_dir, const char *hypr_sig);

#endif
