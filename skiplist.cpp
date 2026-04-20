/*实现功能  插入  查询  删除  随机层数生成

设计
节点设计  使用vector  内存管理更加便捷
{
    存储key  value  存储整个层级
}
跳表类设计  哨兵节点放在整个跳表结构之前
随机层高   
*/


/*随机概率
    随机层高  选用的是1/2  1/4   
*/

#pragma once
#include  <ctime>
#include  <cstdlib>

#include <vector>

//外部出来K和V  由SkipList进行内部的构造和销毁  把产生的Node进行销毁 
//1.k要能够提供默认构造函数 k能够进行比较  实现小于和等于 不等于 2.value要能赋值  
template<typename K,typename V>
class skiplist
{
private:
    struct Node
    {
        K key;
        V value;

        std::vector<Node*>  forward;   //各层的前向指针    记录的是下一个节点的指针
        //存储整个层级  动态往上走的
        //这个forward的初始化 是里面存储了层高加1的空节点
        //forward[0]，，，forward[1]。forward[2] 相当于这些里面都是nullptr    
        Node(K k,V v,int level):key(k),value(v),forward(level+1,nullptr){}
    }


    //需要有一个入口节点 哨兵节点
    Node* head_;
    //限定最高层级
    const int maxheight_;
    //当前最高层级 
    int maxlevel_;
    //要有一个概率值
    const float prob_;
    //记录节点的个数
    int size_;

    //随机出来的是某一个节点当前有多少层级
    int randomlevel()
    {
       int level=0;   //最少也有一个最低层
       //有一个最高层级限制
       //在100以内进行随机  并且不能超过最高层级  
       
       while(level<maxheight_-1&&rand()%100<(prob_*100))
       {
            level++;
       }
       return level;
    }


public:
    //构造函数 要指定最高高度 和概率   maxlevel_ 是当前的层级
    skiplist(int maxHeight=16,float prob=0.5):maxheight_(maxHeight),prob_(prob),maxlevel_(0),size_(0)
    {
        //这里K和Ｖ的默认构造函数需要自己进行书写
        head_=new Node(k(),v(),maxHeight-1);
        //污染全局的随机种子  这里是为了方便   
        srand(seed::time(timer::nullptr));
        
    }
    //当析构函数中出现了资源管理之后  拷贝构造 拷贝赋值运算符  移动构造 移动赋值运算符 五个是一起的这个叫做五原则
    ~skiplist()
    {
        Node* cur=head_;
        while(cur)
        {
            Node* next=cur->next;
            delete cur;
            cur=next;
        }
    }
    //专注于核心逻辑   
    //禁止拷贝构造函数 
    skiplist(const skiplist&) =delete;
    //禁止拷贝赋值函数
    skiplist &operator=(const skiplist&)=delete;
    //禁止移动构造函数
    skiplist(skiplist &&)=delete;
    //禁止移动构造函数
    skiplist &operator=(skiplist&&)=delete;

    //查询不会修改 值  因此需要使用const指针修饰 成员函数  本质是修饰this指针   this本身就不能修改指向 加了const  相当于不能修改指向的值 
     /*当你执行完 curr = curr->forward[0] 后，curr 现在指向的节点只有三种可能：
    正好是目标：curr->key == Key。恭喜，找到了！
    比目标大：比如你要找 17，但 curr 现在指向 18。说明 17 在表里不存在。
    是空指针 (nullptr)：说明你要找的数比表里所有的数都大，已经走到尽头了。*/
    bool search(const K &Key,V &val) const
    {
        Node* curr=head_;
        //从最高层级进行跳跃
        for(int i=maxlevel_;i>=0;i--)
        {
            //进行平级跳跃  小于的时候  
            while(curr->forward[i]&&curr->forward[i]->Key<Key)
            {
                curr=curr->forward[i];
            }
            //降级跳跃  大于的时候 通过for循环来降级跳跃

        }
        //找到接近的停在这个的前一个  之后到第0层 进行搜索 
        curr=curr->forward[0];

        if(curr&&curr->key==key)
        {
            val=curr->key;
            return true;    
        }
        return false;
    }
    //降级跳跃 需要修改前驱节点  
   //因此不能进行复用
    bool  insert(const K& key,const V& val)
    {
        //记录前驱节点的数组
        std::vector<Node*> update(maxheight_,nullptr);
         Node* curr=head_;
        //从最高层级进行跳跃
        for(int i=maxlevel_;i>=0;i--)
        {
            //进行平级跳跃
            while(curr->forward[i]&&curr->forward[i]->Key<Key)
            {
                curr=curr->forward[i];
                update[i]=curr;
            }
            //降级跳跃

        }
        curr=curr->forward[0];
        //插入需要重新构建层级关系
        if(curr&&curr->key==key)
        {
            curr->val=val;
            return false;    
        }
        
        int newlevel_=randomlevel();
        //生成新节点的层数并且更新
        if(newlevel_>maxlevel_)
        {
            for(int i=maxlevel_+1;i<=newlevel_;i++)
            {
                update[i]=head_;
            }
            maxlevel_=newlevel_;
        }

        //更新层级关系
        Node* newNode=new Node(key,val,newlevel_);
        //5->6   先让 5.5指向6 再让5指向5.5
        for(int i=0;i<newlevel_;i++)
        {
            newNode->forward[i]=update[i]->forward[i];
            update[i]->forward[i]=newNode;

        }
        ++size_;
        return true;
    }
    //删除也需要记录前驱节点
    bool remove(const &key)
    {
         //记录前驱节点的数组
        std::vector<Node*> update(maxheight_,nullptr);
        Node* curr=head_;
        //从最高层级进行跳跃
        for(int i=maxlevel_;i>=0;i--)
        {
            //进行平级跳跃
            while(curr->forward[i]&&curr->forward[i]->Key<Key)
            {
                curr=curr->forward[i];
                update[i]=curr;
            }
            //降级跳跃
            
        }
        curr=curr->forward[0];
       
        if(!curr&&curr->key!=key)
        {
            return false;
        }
        //如果有该节点 删除所有层级的该节点
        for(int i=0;i<=maxlevel_;i++)
        {
            //从底向上找  
            if(update[i]->forward[i]!=curr)
            {
                break;
            }
            update[i]->forward[i]=curr;
        }
        delete curr;
        --size_;

        //可能删除最高层级  
        while(maxlevel_>0&&!head_->forward[maxlevel_])
        {
            maxlevel_--;
        }
        return true;
    }   
    //返回跳表的长度
    int size() const{ return size_;}
    //返回跳表是否为空
    bool empty() const{return size_==0;}
    //打印的功能    
    void display() const{}
};




//跳表类的设计 需要一个哨兵节点  入口节点 

//随机层高   不暴露给外部使用   核心功能

//实现查询    最核心的逻辑  根据Key值来进行查询

//实现插入  增加和修改是同一个接口

//实现删除

//测试代码