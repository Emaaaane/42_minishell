/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hacharka <hacharka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 21:09:20 by imel-haj          #+#    #+#             */
/*   Updated: 2025/07/02 18:56:54 by hacharka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
#define MINISHELL_H
// extern int g_exit_status;

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdbool.h>
#include <string.h> 
#include <limits.h>
#include <stdbool.h>
// #include <readline/readline.h>
// // #include <readline/history.h>
// #include "/Users/hacharka/.brew/opt/readline/include/readline/readline.h"
// #include "/Users/hacharka/.brew/opt/readline/include/readline/history.h"
# include "/Users/imel-haj/goinfre/homebrew/opt/readline/include/readline/history.h"
# include "/Users/imel-haj/goinfre/homebrew/opt/readline/include/readline/readline.h"


typedef enum s_type
{
	WORD,
	PIPE,
	REDIR_IN,
	REDIC_OUT,
	HEREDOC,
	APPEND,
	AND,
}	t_type;


typedef struct	s_redirect
{
	char				*file;
	t_type				type;
	int					expand_in_body;
	int					ambiguous_red;
	struct s_redirect	*next;
	
}	t_redirect;

typedef struct s_env
{
	char			*key;
	char			*value;
	int				exported;
	struct s_env	*next;
	struct s_env	*prev;
} t_env;


// cat : in = ?
// cat : out = ?
typedef struct	s_cmnd // cat << h < in 
{
	char			**args; /// cat 
	int				is_builtin;
	char            *path;
	t_redirect		*red; // < in  4 = open(in) 
	int				fd_hrd[2]; // default fd[0] = 3 ; fd[1] = 3 // > ddddddddddddd
	int				expanded;
	int 			std_back[2];
	int				fd_inout[2];
	int				fd_pipe[2];
	struct s_cmnd	*next;
	struct s_cmnd 	*prev;
}	t_cmnd;


typedef enum s_quote_type
{
	GENERAL,
	SINGLE,
	DOUBLE,
}	t_quote;

typedef struct	s_token
{
	char			*value;
	t_type			token_type;
	t_quote			q_type;
	int				space;
	int				expanded;
	struct s_token	*next_token;
	int				ambiguous_red;
}	t_token;



//LIBFT
char	*ft_strnstr(const char *haystack, const char *needle, size_t len);
char		*ft_strchr(const char *s, int c);
char		**ft_split(char const *s, char c);
int			ft_strcmp(const char *s1, const char *s2);
char		*ft_strdup(const char *s1);
size_t		ft_strlen(const char *s);
int ft_strncmp(char *s1, char *s2, int n);
char		*ft_substr(char const *s, unsigned int start, size_t len);
int			ft_isspace(char c);
size_t		ft_strlcpy(char *dst, const char *src, size_t dstsize);
int ft_strncmp(char *s1, char *s2, int n);
char	*ft_strjoin(char const *s1, char const *s2);
int	ft_isdigit(int c);
int is_numeric(const char *str);
int	ft_isalnum(int c);
int	ft_isalpha(int c);
char	*ft_itoa(int n);
void ft_putstr_fd(char *str, int fd);

//PARSING
t_token		*tokenize(char *input);
t_type		get_token_type(char *value);
int			isquotes(char *line);
void		free_tkns(t_token **tkns);
int			isoperator(t_type tkns);
void		free_args(char	**args);
t_cmnd		*commande_node(t_token *data, t_env *env);
int			args(t_token *data);
t_token		*create_node(char *data);
t_redirect	*redirect_node(t_type red, char *file, int quoted, int ambiguous_red);
void		add_list(t_cmnd **head, t_cmnd *node);
int			isredirection(t_token *tkns);
void		append_redir(t_redirect **head, t_redirect *new);
void		free_commandes(t_cmnd **command);
void 		print_minishell_logo(void);
// t_cmnd		*parser(t_token *tokens);
t_env		*init_env_from_envp(char **envp);
void		add_env(t_env **env_list, char *key, char *value, int exported);
t_env		*new_env_var(char *key, char *value, int exported);
void		free_env(t_env *env);
void		handler(int sig);
char		set_quotes(char *s);
// int			split_pipe(char	*input, t_token **tokens);
// int			split_and(char *input, t_token **tokens);
int			split_operator(char *input, t_token **tokens);
int			split_quotes(char *input, t_token **tokens);
int			split_words(char *input, t_token **tokens);
int			split_the_red(char	*input, t_token **tokens);
void		free_red(t_redirect **red);
void		arguments(t_token *data, t_cmnd **node);
int			print_error(char *msg, char *detail, int code);
int			check_redi(char *input, int *i);
int			check_quotes(char *input, int *i);
int			check_pipe(char *input, int *i);
int			check_syntax(char *input);
int			is_redi(char c);
int			is_quotes(char c);
void	print_result(t_token *tokens);
// void	print_command(t_cmnd *command);
t_cmnd		*parser(t_token *tokens, t_env *env);
void		add_to_list(t_token **head, t_token *node);
void		add_to_tokens(t_token **list, char *value);
int			should_expand(t_token *data);
char		*expand_var(char *data, t_env *env);
void		add_to_tokens_with_space(t_token **tokens, char *val, int has_space);
int			check_syntax_name(char *str);
t_token		*join_tokens(t_token *tmp, t_cmnd **node, int *i);
void		get_quote_type(char quote, t_token **tokens);
int	invalide_variable(char *str);
char	*set_the_rest(char *str, int i, char *ret);
char	*ft_strjoin_free(char *s1, char *s2);
int	exit_status(int i, char **ret);
int	variable_expansion(char *str, int i, char **ret, t_env *env);
void	expand_variable(t_token **tmp, t_env *env, int *flag);
void	error_message(int error_num, char *message, char *cmd);
t_token	*skip_delimiter(t_token *current);
void	insert_token_after(t_token **current, char *word);
//EXECUTION

void	concat_value(t_env **env_list, char *arg, char *key, char *value,int exported);
int	split_by_delimiter(char *input, const char *delimiter, char **key,char **value);
t_env	*find_in_env_list(t_env *env_list, char *name);
void	print_export_list(t_env *env_list);
void	export_equal(t_env **env_list, char *arg, char *key, char *value, int exported);
int execute_builtin(t_cmnd *cmd, t_env *env_list);
int is_builtin(char *cmd);
int	builtin_cd(t_cmnd *cmd, t_env **env_list);
void execute_commands(t_cmnd *cmd, t_env *env_list);
char	*get_env_value(char *key, t_env **env_list);
int builtin_pwd(t_env *env_list) ;
void builtin_echo(char **arg);
void builtin_exit(char **args);
int builtin_env(t_cmnd *cmd , t_env *list_env);
void	builtin_export(t_cmnd *cmd, t_env **env_list);
void update_env(t_env **env_list, char *key, char *value);
void builtin_unset(t_env **env_list, t_cmnd *cmd);
void export_with_args(t_cmnd *cmd, t_env **env_list, char *key, char *value, int exported);
int	ft_len(char **args);
void execute_pipeline(t_cmnd *cmd_list, t_env *env_list);
char **find_in_paths(t_env *env);
char **env_list_to_array(t_env *env_list);
int	process_export_arg(t_env **env_list, char *arg, char **key, char **value, int exported);
void	is_exported(t_cmnd *cmd);
bool	handle_heredoc(t_cmnd *cmd);
void init_fds(t_cmnd *cmd);
void close_fds(int *fd);
void read_process(t_cmnd *cmd, char *dilemeter);
bool	heredoc_process(t_cmnd *cmd, char *dilemiter);
bool init_shell(t_cmnd *cmd);
bool reset_shell(t_cmnd *cmd);
bool handle_redirections(t_cmnd *cmd);
bool dup_std_fds(t_cmnd *cmd);
bool set_input(t_cmnd *cmd, t_redirect *red);
bool set_output(t_cmnd *cmd, t_redirect *red);
bool setup_pipe(t_cmnd *cmd);
void	signal_herdoc(int signal);
void	signals_main(void);
void	set_signals_child(void);
char *get_path(t_env *env, char *key);
int	list_size(t_env *list);
bool	wait_and_exit(int last_pid);
bool	check_directory(char *path);
char	*check_if_exist_path(t_cmnd *cmd,t_env *env);
void	child_process(t_env *env, t_cmnd *cmd);
void	parent_process(t_cmnd *cmd);
char	*get_executable_paths(char **path, char *cmd);
void	file_error(int error_num, char *file_name, char *cmd);
int	status_scan(int *status);
bool	wait_and_exit(int last_pid);
void	free_strarray(char ***ptr);
int	exit_s(int status);
#endif