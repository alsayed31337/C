#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#include<curl/curl.h>
#include<cjson/cJSON.h>

typedef struct
{
    char *id;
    char *username;
    char *global_name;
    char *avatar; // https://cdn.discordapp.com/avatars/{userid}/{avatar}.webp?size=256
} Account;

typedef struct
{
    char * id;
} Channel;

typedef struct
{
    int type;
    char * channel_id;
    char * message_id;
} MessageReference;

typedef struct
{
    char * id;
    char *file_name;
    char *url;
    char *content_type;
    u_int64_t size;
} Attachment;

typedef struct
{
    char *id;
    int type; // Type 3 (Is Call)
    char *timestamp;
    char *edited_timestamp;
    char *content;
    MessageReference *message_reference;
    int attachments_count;
    Attachment *attachments;
    Account author;
    Channel channel;
} Message;

struct MemoryStruct {
  char *memory;
  size_t size;
};

static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp);
char *concat(const char *a, const char *b);
void parse_json_array(const char *json_string, Message **message, int *count);

int main() {
    char *token = "XXX";
    char *channelId = "XXX";
       
    char *authorization_header = concat("Authorization: ", token);
    char *getMessagesAPI = concat(concat("https://discord.com/api/v9/channels/", channelId), "/messages?limit=100");
    
    CURL *curl;
    CURLcode res;
    struct MemoryStruct chunk_response;
    chunk_response.memory = malloc(1);
    chunk_response.size = 0;

    
    curl = curl_easy_init();
    if(curl) {
        struct curl_slist *chunk = NULL;
    
        /* Modify a header curl otherwise adds differently */
        chunk = curl_slist_append(chunk, authorization_header);
    
        /* set our custom set of headers */
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, chunk);

        curl_easy_setopt(curl, CURLOPT_URL, getMessagesAPI);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);

        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk_response);

        res = curl_easy_perform(curl);
        /* Check for errors */
        if(res != CURLE_OK)
        fprintf(stderr, "curl_easy_perform() failed: %s\n",
                curl_easy_strerror(res));
    
        /* always cleanup */
        curl_easy_cleanup(curl);
    
        /* free the custom headers */
        curl_slist_free_all(chunk);
    }
    
    Message *message = NULL;
    int count = 0;
    parse_json_array(chunk_response.memory, &message, &count);
    for (size_t i = 0; i < count; i++)
    {
        printf("id: %s\n\ttype: %i\n\tcontent: %s\n\ttimestamp: %s\n\tedit timestamp: %s\n\tauthor info:\n\t\tid: %s\n\t\tusername: %s\n\t\tglobal name: %s\n\t\tavatar: %s\n", message[i].id, message[i].type, message[i].content, message[i].timestamp, message[i].edited_timestamp, message[i].author.id, message[i].author.username, message[i].author.global_name, message[i].author.avatar);
        for (size_t j = 0; j < message[i].attachments_count; j++)
        {
            printf("\tattachments info:\n\t\tid: %s\n\t\tfile name: %s\n\t\turl: %s\n\t\tcontent type: %s\n\t\tfile size: %i\n", message[i].attachments[j].id, message[i].attachments[j].file_name, message[i].attachments[j].url, message[i].attachments[j].content_type, message[i].attachments[j].size);
        }
    }
    return 0 ;
}


char *concat(const char *a, const char *b){
    int lena = strlen(a);
    int lenb = strlen(b);
    char *con = malloc(lena+lenb+1);
    memcpy(con,a,lena);
    memcpy(con+lena,b,lenb+1);        
    return con;
}

void parse_json_array(const char *json_string, Message **message, int *count) {
    cJSON *json_array = cJSON_Parse(json_string);
    
    if (json_array == NULL) {
        printf("Error parsing JSON\n");
        exit(1);
    }

    int array_size = cJSON_GetArraySize(json_array);
    *message = malloc(sizeof(Message) * array_size);
    *count = array_size;

    for (int i = 0; i < array_size; i++) {
        cJSON *json_person = cJSON_GetArrayItem(json_array, i);

        cJSON *id = cJSON_GetObjectItemCaseSensitive(json_person, "id");
        cJSON *type = cJSON_GetObjectItemCaseSensitive(json_person, "type");
        cJSON *content = cJSON_GetObjectItemCaseSensitive(json_person, "content");
        cJSON *timestamp = cJSON_GetObjectItemCaseSensitive(json_person, "timestamp");
        cJSON *edited_timestamp = cJSON_GetObjectItemCaseSensitive(json_person, "edited_timestamp");
        cJSON *author = cJSON_GetObjectItemCaseSensitive(json_person, "author");
        cJSON *attachments = cJSON_GetObjectItemCaseSensitive(json_person, "attachments");
        cJSON *message_reference = cJSON_GetObjectItemCaseSensitive(json_person, "message_reference");
        cJSON *channel_id = cJSON_GetObjectItemCaseSensitive(json_person, "channel_id");

        if (cJSON_IsString(id)) {
            (*message)[i].id = strdup(id->valuestring);
        }

        if (cJSON_IsNumber(type)) {
            (*message)[i].type = type->valueint;
        }

        if (cJSON_IsString(content) && (content->valuestring != NULL)) {
            (*message)[i].content = strdup(content->valuestring);
        }

        if (cJSON_IsString(timestamp) && (timestamp->valuestring != NULL)) {
            (*message)[i].timestamp = strdup(timestamp->valuestring);
        }
        
        if (cJSON_IsString(edited_timestamp) && (edited_timestamp->valuestring != NULL)) {
            (*message)[i].edited_timestamp = strdup(edited_timestamp->valuestring);
        } else {
            (*message)[i].edited_timestamp = "N/A";
        }

        if (cJSON_IsObject(author)) {
            cJSON *id = cJSON_GetObjectItemCaseSensitive(author, "id");
            (*message)[i].author.id = strdup(id->valuestring);

            cJSON *username = cJSON_GetObjectItemCaseSensitive(author, "username");
            (*message)[i].author.username = strdup(username->valuestring);

            cJSON *global_name = cJSON_GetObjectItemCaseSensitive(author, "global_name");
            (*message)[i].author.global_name = strdup(global_name->valuestring);

            cJSON *avatar = cJSON_GetObjectItemCaseSensitive(author, "avatar");
            if (cJSON_IsString(avatar) && (avatar->valuestring != NULL)) {
                (*message)[i].author.avatar = strdup(avatar->valuestring);
            } else {
                (*message)[i].author.avatar = "";
            }
        }

        if (cJSON_IsString(channel_id)) {
            (*message)[i].channel.id = strdup(channel_id->valuestring);
        }

        if (cJSON_IsObject(message_reference)) {
            cJSON *id = cJSON_GetObjectItemCaseSensitive(author, "id");
            (*message)[i].author.id = strdup(id->valuestring);
        }

        if (cJSON_IsArray(attachments)) {
            int attachments_array_size = cJSON_GetArraySize(attachments);
            (*message)[i].attachments = malloc(sizeof(Message) * attachments_array_size);
            (*message)[i].attachments_count = attachments_array_size;
            for (size_t j = 0; j < attachments_array_size; j++)
            {
                cJSON *json_attachments = cJSON_GetArrayItem(attachments, j);
                cJSON *id = cJSON_GetObjectItemCaseSensitive(json_attachments, "id");
                cJSON *file_name = cJSON_GetObjectItemCaseSensitive(json_attachments, "filename");
                cJSON *url = cJSON_GetObjectItemCaseSensitive(json_attachments, "url");
                cJSON *content_type = cJSON_GetObjectItemCaseSensitive(json_attachments, "content_type");
                cJSON *file_size = cJSON_GetObjectItemCaseSensitive(json_attachments, "size");
                
                if (cJSON_IsString(id)) {
                    (*message)[i].attachments[j].id = strdup(id->valuestring);
                }

                if (cJSON_IsString(file_name)) {
                    (*message)[i].attachments[j].file_name = strdup(file_name->valuestring);
                }

                if (cJSON_IsString(url)) {
                    (*message)[i].attachments[j].url = strdup(url->valuestring);
                }

                if (cJSON_IsString(content_type)) {
                    (*message)[i].attachments[j].content_type = strdup(content_type->valuestring);
                }

                if (cJSON_IsNumber(file_size)) {
                    (*message)[i].attachments[j].size = file_size->valueint;
                }
            }            
        }
    }

    cJSON_Delete(json_array);
}

static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp) {
  size_t realsize = size * nmemb;
  struct MemoryStruct *mem = (struct MemoryStruct *)userp;

  char *ptr = realloc(mem->memory, mem->size + realsize + 1);
  if(ptr == NULL) {
    // out of memory!
    printf("not enough memory (realloc returned NULL)\n");
    return 0;
  }

  mem->memory = ptr;
  memcpy(&(mem->memory[mem->size]), contents, realsize);
  mem->size += realsize;
  mem->memory[mem->size] = 0;

  return realsize;
}
