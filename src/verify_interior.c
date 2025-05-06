#include "cub3d.h"

char *remove_newline(char *str)
{
    int len = strlen(str);

    if (len > 0 && str[len - 1] == '\n')
    {
        str[len - 1] = '\0';
    }
    return str;
}

void verify_path_textura(char *av)
{
    char **path;

    path = ft_split(av, '.');
    if (vetor_length(path) > 2)
    {
        printf("ERROR: CAMINHO DE TEXTURA INVÁLIDA: %s\n", av);
        exit(1);
    }
    if (ft_strncmp(path[vetor_length(path) - 1], "xpm", 3) != 0)
    {
        printf("ERROR: EXTENSÃO INVÁLIDA: %s\n", av);
        exit(1);
    }
    close(on_file(av));
}

void verfiy_line(char *line, char *text)
{
    char *str;

    str = line;
    while (ft_isspace(*str))
        str++;
    if (ft_strncmp(str, text, 3) == 0)
    {
        str += 2;
        while (ft_isspace(*str)) str++;
        if (*str == '\0')
        {
            printf("ERROR: CAMINHO INVÁLIDO!\n");
            free(str);
            exit(1);
        }

        if (!file_exists(remove_newline(str)))
        {
            printf("not found %s\n", str);
        }

        init_data()->north = (char *)malloc(ft_strlen(remove_newline(str)) + 1);
        if (!init_data()->north)
            verify_path_textura(remove_newline(str));
        init_cub()->data.north = (char *)malloc(ft_strlen(remove_newline(str)) + 1);
        if (!init_cub()->data.north)
        {
            printf("ERROR: Falha ao alocar memória para o caminho de '%s'.\n", text);
            free(line);
            exit(1);
        }
        ft_strcpy(init_data()->north, remove_newline(str));
        printf("Caminho para '%s': %s\n",text, init_data()->north);
    }
}

void verfiy_interior(char **av)
{
    int fd;
    char *line;

    fd = on_file(av[1]);
    while ((line = get_next_line(fd)) != NULL)
    {
        if (ft_strchr(line, '\t') != NULL)
        {
            free(line);
            printf("ERROR: MAPA INVÁLIDO, CARACTER \\t");
            close(fd);
            exit(1);
        }
        if (line[0] == '\n')
            continue;
        verfiy_line(line, "NO ");
        verfiy_line(line, "SO ");
        verfiy_line(line, "WE ");
        verfiy_line(line, "EA ");
        free(line);
    }
    close(fd);
}
