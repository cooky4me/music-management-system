#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct music{
    char title[30];
    char singer[20];
    char genre[10];
    char album[30];
    char path[50];
}; //音乐结构体

void add_music(FILE *fp) //添加音乐
{
    struct music melody;
    
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    
    printf("Title: ");
    fgets(melody.title,30,stdin);
    melody.title[strcspn(melody.title, "\n")] = '\0';

    printf("Singer: ");
    fgets(melody.singer, 20, stdin);
    melody.singer[strcspn(melody.singer, "\n")] = '\0';

    printf("Genre: ");
    fgets(melody.genre, 10, stdin);
    melody.genre[strcspn(melody.genre, "\n")] = '\0';

    printf("Album: ");
    fgets(melody.album, 30, stdin);
    melody.album[strcspn(melody.album, "\n")] = '\0';

    printf("Path: ");
    fgets(melody.path, 50, stdin);
    melody.path[strcspn(melody.path, "\n")] = '\0';

    fwrite(&melody,sizeof(struct music),1,fp);
    printf("Music successfully added!\n");
}

int delete_music(char ttl[30],FILE *fp) //删除音乐
{
    FILE *ffp = fopen("tem.dat","wb+");

    if(ffp == NULL)
    {
        printf("File failed to open.\n");
        return 1;
    }

    struct music s;

    rewind(fp);

    while(fread(&s,sizeof(struct music),1,fp) == 1)
    {
        if(strcmp(ttl,s.title) != 0)
        {
            fwrite(&s,sizeof(struct music),1,ffp);
        }
    }

    fclose(ffp);

    remove("music.dat");
    rename("tem.dat", "music.dat");

    printf("Music successfully deleted!\n");
    return 0;
}

void modify_info(char ttl[30],FILE *fp) //修改音乐信息
{
    char part[10];
    char bla[50];
    printf("Which part of information would you like to modify?"
    "(title,singer,genre,album or path)");
    scanf("%s",part);
    getchar();
    printf("The modified %s:",part);
    fgets(bla,sizeof(bla),stdin);
    bla[strcspn(bla,"\n")] = '\0';

    struct music s;
    rewind(fp);
    if(strcmp(part,"title") == 0)
    {
        while(fread(&s,sizeof(struct music),1,fp) == 1)
        {
            if(strcmp(s.title,ttl) == 0)
            {
                strcpy(s.title,bla);
                
                fseek(fp,-sizeof(struct music),SEEK_CUR);

                fwrite(&s,sizeof(struct music),1,fp);
                break;
            }
        }
    }
    else if(strcmp(part,"singer") == 0)
    {
        while(fread(&s,sizeof(struct music),1,fp) == 1)
        {
            if(strcmp(s.title,ttl) == 0)
            {
                strcpy(s.singer,bla);
                
                fseek(fp,-sizeof(struct music),SEEK_CUR);

                fwrite(&s,sizeof(struct music),1,fp);
                break;
            }
        }
    }
    else if(strcmp(part,"genre") == 0)
    {
        while(fread(&s,sizeof(struct music),1,fp) == 1)
        {
            if(strcmp(s.title,ttl) == 0)
            {
                strcpy(s.genre,bla);
                
                fseek(fp,-sizeof(struct music),SEEK_CUR);

                fwrite(&s,sizeof(struct music),1,fp);
                break;
            }
        }
    }
    else if(strcmp(part,"album") == 0)
    {
        while(fread(&s,sizeof(struct music),1,fp) == 1)
        {
            if(strcmp(s.title,ttl) == 0)
            {
                strcpy(s.album,bla);
                
                fseek(fp,-sizeof(struct music),SEEK_CUR);

                fwrite(&s,sizeof(struct music),1,fp);
                break;
            }
        }
    }
    else if(strcmp(part,"path") == 0)
    {
        while(fread(&s,sizeof(struct music),1,fp) == 1)
        {
            if(strcmp(s.title,ttl) == 0)
            {
                strcpy(s.path,bla);
                
                fseek(fp,-sizeof(struct music),SEEK_CUR);

                fwrite(&s,sizeof(struct music),1,fp);
                break;
            }
        }
    }
    else
    {
        printf("Invalid field.\n");
        return;
    }

    printf("Music information successfully modified!\n");
}

void search_music(char ttl[30],FILE *fp) //查询音乐
{
    struct music s;
    rewind(fp);
    while(fread(&s,sizeof(struct music),1,fp) == 1)
    {
        if(strcmp(ttl,s.title) == 0)
        {
            printf("Title: %s\n",s.title);
            printf("Singer: %s\n",s.singer);
            printf("Genre: %s\n",s.genre);
            printf("Album: %s\n",s.album);
            printf("Path: %s\n",s.path);
        }
    }
}

void play_music(char ttl[30],FILE *fp) //播放音乐
{
    struct music s;
    rewind(fp);
    while(fread(&s,sizeof(struct music),1,fp) == 1)
    {
        if(strcmp(ttl,s.title) == 0)
        {
            char cmd[60];
            sprintf(cmd,"start %s",s.path);
            system(cmd);
        }
    }
}

int main()
{
    FILE *fp = fopen("music.dat","rb+");
    if(fp == NULL)
        fp = fopen("music.dat","wb+");

    int choice;

    while(1)
    {
        printf("====================Menu===================\n");
        printf("Add music: 1\n");
        printf("Delete music: 2\n");
        printf("Modify music information: 3\n");
        printf("Search music: 4\n");
        printf("Play music: 5\n");
        printf("Exit: 0\n\n");
        printf("Please enter your choice:");
        scanf("%d",&choice);

        switch (choice)
        {
        case 1:
            add_music(fp);
            break;
        
        case 2:
            printf("The title of the music:");
            char ttl[30];
            int ch;
            while((ch=getchar())!='\n' && ch!=EOF);
            fgets(ttl,sizeof(ttl),stdin);
            ttl[strcspn(ttl,"\n")] = '\0';
            delete_music(ttl,fp);
            break;
        
        case 3:
            printf("The title of the music:");
            char ttl1[30];
            int ch1;
            while((ch1=getchar())!='\n' && ch1!=EOF);
            fgets(ttl1,sizeof(ttl1),stdin);
            ttl1[strcspn(ttl1,"\n")] = '\0';
            modify_info(ttl1,fp);
            break;

        case 4:
            printf("The title of the music:");
            char ttl2[30];
            int ch2;
            while((ch2=getchar())!='\n' && ch2!=EOF);
            fgets(ttl2,sizeof(ttl2),stdin);
            ttl2[strcspn(ttl2,"\n")] = '\0';
            search_music(ttl2,fp);
            break;

        case 5:
            printf("The title of the music:");
            char ttl3[30];
            int ch3;
            while((ch3=getchar())!='\n' && ch3!=EOF);
            fgets(ttl3,sizeof(ttl3),stdin);
            ttl3[strcspn(ttl3,"\n")] = '\0';
            play_music(ttl3,fp);
            break;
        
        case 0:
            return 0;

        default:
            printf("Invalid input. Please try again.");
            break;
        }
    }

    fclose(fp);
}