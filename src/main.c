#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <yyjson.h>
#include <unistd.h>
#include <curl/curl.h>
#include <stdlib.h>

#define BASE_TIME 7200


CURL *curl = NULL;
CURLcode res = CURLE_OK;
struct curl_slist *headers = NULL;
yyjson_doc *idoc = NULL;
yyjson_doc *idoc_conf = NULL;
yyjson_mut_doc *mdoc = NULL;
char stay_alive = 1;

void cleanup(int signal){

stay_alive = 0;

if(headers){
    curl_slist_free_all(headers);
    headers = NULL;
}


if (curl){
    curl_easy_cleanup(curl);
    curl = NULL;
}

if (idoc)
{
    yyjson_doc_free(idoc);
    idoc = NULL;
}

if (mdoc)
{
    yyjson_mut_doc_free(mdoc);
    mdoc = NULL;
}

curl_global_cleanup();

exit(0);

}


unsigned long rand_num(){
    
unsigned long rand_num;
    
uint64_t r = ((uint64_t)rand() << 32) | rand();

return rand_num;

 }


int main(void){
 
if (signal(SIGINT, cleanup ) == SIG_ERR) {
    printf("Error: cannot handle SIGINT\n");
    return 1;
}


unsigned long random_num;

yyjson_read_err req_err;
yyjson_read_err conf_err;

idoc = yyjson_read_file("request.json", 0, NULL, &req_err);
idoc_conf = yyjson_read_file("config.json", 0, NULL, &conf_err);


if (!idoc) {
    printf("Error parsing request.json: %s\n", req_err.msg);
    return 1;
}

if (!idoc_conf){
    printf("Error parsing config.json %s\n", req_err.msg);
    return 1;
}


yyjson_val *conf_root = yyjson_doc_get_root(idoc_conf);

yyjson_val *token_json = yyjson_obj_get(conf_root, "token");
const char *token_str = yyjson_get_str(token_json);

int token_len = 15 + strlen(token_str) + 1;

char token[token_len];
memcpy(token, "Authorization: ", 15);
strcpy(token + 15, token_str);



mdoc = yyjson_doc_mut_copy(idoc,NULL);

free(idoc);
idoc = NULL;

curl_global_init(CURL_GLOBAL_DEFAULT);
curl = curl_easy_init();


if (!curl){
    printf("There was a problem initializing curl\n");
    yyjson_doc_free(idoc);
    yyjson_mut_doc_free(mdoc);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 1;
}


headers = curl_slist_append(headers, "Content-Type: application/json");
headers = curl_slist_append(headers, token);
headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/136.0.0.0 Safari/537.36");


yyjson_mut_val *mutable_root = yyjson_mut_doc_get_root(mdoc);


unsigned int time_to_wait;

char nonce_str[32];

srand(time(NULL));

while (stay_alive == 1){


random_num = rand_num();

sprintf(nonce_str, "%lu", random_num); 
yyjson_mut_val *nonce_key = yyjson_mut_str(mdoc, "nonce");
yyjson_mut_val *nonce_val = yyjson_mut_str(mdoc, nonce_str);

yyjson_mut_obj_replace(mutable_root,nonce_key, nonce_val);


char *request_str = yyjson_mut_write(mdoc, 0, NULL);

printf("Here's the request:\n %s\n", request_str);
   
curl_easy_setopt(curl, CURLOPT_URL, "https://discord.com/api/v9/interactions");
curl_easy_setopt(curl, CURLOPT_POST, 1L);
curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request_str);
curl_easy_setopt(curl, CURLOPT_VERBOSE, 0L);
curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

res = curl_easy_perform(curl);

        
if(res != CURLE_OK) {
    fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
 }

time_to_wait = BASE_TIME + rand() % 1300; 

printf("Making the thread sleep for %d seconds\n", time_to_wait);

sleep(time_to_wait);

}  
   
 return 0;
}



