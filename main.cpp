#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>

//реализируйте серузкузацую и десерилизацию списка листноде где:
//прев и некст указывают на передыщый/следующий елемент списка
//ранд укасывает произвольный елемент этого же списка или нуллптр
//каждый елемент содержит строку дата

//необходимо:
//1. считат текстовое описание списка из файка инлет.ин
//2. построит связанный список листноде* хеад по этим данным
//3. сеарилизовать список в бинартй файл оутлет.оут

//2. формат файла инлет.ин
//мростой текстовый формат. Каждая строка опывает один узел:
// <data>;<rand_index>

struct ListNode{
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

//TODO: ADD RAND NODE
ListNode* createNode(std::string data){
    ListNode* node = new ListNode;
    node->data = data;
    node->prev = nullptr;
    node->next = nullptr;
    node->rand = nullptr;
    return node;
}

ListNode* addNode(ListNode* head, std::string data){
    ListNode* node = createNode(data);

    node->next = head;
    node->prev = nullptr;
    if (head != nullptr){
        head->prev = node;
    }
  
    return node;
}

//DEBUG PRINT FUNCTION
void printListtoConsole(ListNode* node){
    // while(node != nullptr){
    //     std::cout << "data: " << node->data << " " << node << " prev: " << node->prev << " next: " << node->next << " " << "rand: " << node->rand << "\n";
    //     node = node->next;
    // }
    while(node!= nullptr){
        std::cout << "data: " << node->data << " rand: ";
        if(node->rand != nullptr){
            std::cout << node->rand->data;
        }else{
            std::cout << "EMPTY";
        }
        std::cout << "\n";
        node = node->next;
    }
}

//READ FILE
void readInFile(std::vector<std::pair<std::string, int>>& inList){
   
    std::ifstream file("inlet.in"); //open file for reading

    //check if open properly
    if(!file.is_open()){
        std::cout << "cannot open file \n";
        exit(1);
    }

    char c;
    std::string data = "";
    std::string num = "";

    while(file.get(c)){

        //get first part of the line
        while(c != ';' && file){
            data += c;
            file.get(c);
        }

        file.get(c); //skipping ';'
        
        //get second part of the line
        while(c != '\n' && file){
            num +=c;
            file.get(c);
        }
        
        //push to pair vector
        inList.push_back({data, std::stoi(num)});
        
        //reset temps
        data = "";
        num = "";
    }
    file.close();
}

void indexNodes(ListNode* tail, std::vector<std::pair<std::string, int>>& pairs,  std::vector<ListNode*>& nodeptrs){
   
    //std::vector<ListNode*> nodeptrs;

    ListNode* current = tail;
    while(current != nullptr){
        nodeptrs.push_back(current);
        current = current->prev;
    }

    for (size_t i = 0; i < nodeptrs.size(); i++)
    {
        int randIndex = pairs[i].second;
        if(randIndex >= 0 && randIndex < (int)nodeptrs.size()){
            nodeptrs[i]->rand = nodeptrs[randIndex];
        }else{
            nodeptrs[i]->rand = nullptr;
        }
    }
}

void writeOutFIle(std::vector<ListNode*>& nodeptrs){

    std::ofstream file("outlet.outt"); //the .out extention is used for execution files in Linux
      if (!file.is_open()) {
        std::cout << "Cannot open output file\n";
        return;
    }

    //OLD double loop O(N^2) solution
    // for (size_t i = 0; i < nodeptrs.size(); i++)
    // {
    //     int randIndex = -1;
    //     if (nodeptrs[i]->rand != nullptr) {
    //         for (size_t j = 0; j < nodeptrs.size(); j++) {
    //             if (nodeptrs[j] == nodeptrs[i]->rand) {
    //                 randIndex = j;
    //                 break;
    //             }
    //         }
    //     }
    //     file << nodeptrs[i]->data << ";" << randIndex << "\n";
    // }

    std::unordered_map<ListNode*, int> indexMap;
    indexMap.reserve(nodeptrs.size());

    // store to map: O(n)
    for (size_t i = 0; i < nodeptrs.size(); i++){
        indexMap[nodeptrs[i]] = i;
    }

    //Write to each node O(n)
    for (size_t i = 0; i < nodeptrs.size(); i++) {
        int randIndex = -1;
        if (nodeptrs[i]->rand){
            randIndex = indexMap[nodeptrs[i]->rand];
        }
        file << nodeptrs[i]->data << ";" << randIndex << "\n";
    }
    file.close();
}

int main(int argc, char const *argv[])
{
    ListNode* head = nullptr;
    std::vector<std::pair<std::string, int>> inList;
    std::vector<ListNode*> nodeptrs;

    readInFile(inList);

    //DEBUG LIST:
    // for (size_t i = 0; i < inList.size(); i++)
    // {
    //     std::cout << inList[i].first << " " << inList[i].second << "\n";
    // }

    for (size_t i = 0; i < inList.size(); i++)
    {
        head = addNode(head, inList[i].first);
    }

    ListNode* tail = head;
    while(tail != nullptr && tail->next != nullptr){
        tail = tail->next;
    }

    //std::cout << "tail is: " << tail->data << "\n";

    indexNodes(tail, inList, nodeptrs);
    
    printListtoConsole(head);
    
    writeOutFIle (nodeptrs);

    return 0;
}
