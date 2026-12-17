
/**
 * @implemention :  constexpr_map
 * @filename: <include/constexpr-map.hpp>
 * @using concepts: Binary Search Tree (BST)
 * 
 */



#ifndef CONSTEXPR_MAP_HPP
#define CONSTEXPR_MAP_HPP




#include <array>
#include <cstddef>
#include <stdexcept>



namespace saras{
	template<typename KTP,typename VTP,size_t CAPACITY=10000>
	class constexpr_map{
		private:
		struct node{
			KTP KEY{};
			VTP VALUE{};
			bool is_active=false;
		
			size_t LCI=0;
			size_t RCI=0;
			
			constexpr node()=default;
			
			constexpr node(KTP key,bool flags,size_t lci,size_t rci){
				this->KEY=key;
				this->is_active=flags;
				this->LCI=lci;
				this->RCI=rci;
				
			}
			constexpr node(const node& other){
				this->KEY=other.KEY;
				this->VALUE=other.VALUE;
				this->is_active=other.is_active;
			
		
				this->LCI=other.LCI;
				this->RCI=other.RCI;
				
			}
			constexpr node& operator =(const node& other){
				this->KEY=other.KEY;
				this->VALUE=other.VALUE;
				this->is_active=other.is_active;
			
				this->LCI=other.LCI;
				this->RCI=other.RCI;
				
				return *this;
				
			}
				
				
		};
		std::array<size_t,CAPACITY>removed_indexlist{};
		size_t removed_indexlist_size=0;
		
		std::array<node,CAPACITY+1>datalist{};
		size_t nxt_allocatment_index=1;
		size_t inserted_datalist_size=0;
		
		public:
		constexpr constexpr_map()=default;
		constexpr constexpr_map(std::initializer_list<std::pair<KTP,VTP>>initizer_list){
			if (initizer_list.size()<=datalist.size()){
		    	inserted_datalist_size=0;
	     		nxt_allocatment_index=1;
	    		for(auto [key,value]:initizer_list)this->operator [](key)=value;
	    	}
			
		}
		constexpr constexpr_map(const constexpr_map& other){
			if(other.datalist.size()==this->datalist.size()){
		    	this->datalist=other.datalist;
		    	this->nxt_allocatment_index=other.nxt_allocatment_index;
	    		this->inserted_datalist_size=other.inserted_datalist_size;
	    		
	    		this->removed_indexlist=other.removed_indexlist;
	    		this->removed_indexlist_size=other.removed_indexlist_size;
	    	}
			
		}
		constexpr constexpr_map& operator =(const constexpr_map& other){
			if(other.datalist.size()==this->datalist.size()){
	    		this->datalist=other.datalist;
	    		this->nxt_allocatment_index=other.nxt_allocatment_index;
	    		this->inserted_datalist_size=other.inserted_datalist_size;
	    		
	    		this->removed_indexlist=other.removed_indexlist;
	    		this->removed_indexlist_size=other.removed_indexlist_size;
	    	}
			
			return *this;
			
		}
		constexpr constexpr_map bitand operator =(std::initializer_list<std::pair<KTP,VTP>>initial_list){
			if(initial_list.size()<=datalist.size()){
	    		nxt_allocatment_index=1;inserted_datalist_size=0;
		    	for(auto [key,value]:initial_list)this->operator [](key)=value;
		    }
			return *this;
			
		}
		constexpr VTP& operator [](KTP key){
			if(inserted_datalist_size==CAPACITY)throw std::out_of_range("error: out of index");
			
			std::pair<size_t,size_t>target_index=find_index(key);
			
			if(target_index.first==0 && target_index.second==0){
				datalist[1]=node(key,true,0,0);
				nxt_allocatment_index++;
				inserted_datalist_size++;
				return datalist[1].VALUE;
			}
			if(target_index.second!=0)return datalist[target_index.second].VALUE;
			
			if(removed_indexlist_size>0){
				size_t new_index=removed_indexlist[--removed_indexlist_size];
				datalist[new_index]=node(key,true,0,0);
				
				if(datalist[target_index.first].KEY < key)datalist[target_index.first].RCI=new_index;
				else if(datalist[target_index.first].KEY > key)datalist[target_index.first].LCI=new_index;
				inserted_datalist_size++;
				
				return datalist[new_index].VALUE;
			}
			
			datalist[nxt_allocatment_index]=node(key,true,0,0);
			
			if(datalist[target_index.first].KEY < key)datalist[target_index.first].RCI=nxt_allocatment_index;
			else if(datalist[target_index.first].KEY > key)datalist[target_index.first].LCI=nxt_allocatment_index;
			inserted_datalist_size++;
			
			return datalist[nxt_allocatment_index++].VALUE;
			
		}
		constexpr std::pair<size_t,size_t> find_index(KTP key)const noexcept{
			size_t prev_index=0;
			size_t current_index=1;
			
			while(datalist[current_index].is_active==true){
				if(datalist[current_index].KEY ==key)return {prev_index,current_index};
				else if(datalist[current_index].KEY < key){
					prev_index=current_index;
					current_index=datalist[current_index].RCI;
				}
				else if(datalist[current_index].KEY > key){
					prev_index=current_index;
					current_index=datalist[current_index].LCI;
				}
				
			}
			return {prev_index,0};
			
		}
		constexpr bool count(KTP key)const noexcept{
			return find_index(key).second!=0;
		
		}
		constexpr void erase(KTP key)noexcept{
			std::pair<size_t,size_t>target_index=find_index(key);
			
			if(target_index.second==0)return;
			size_t newking_index=get_newking(target_index.second);
			
			if(target_index.first!=0 && newking_index==0){
				if(datalist[target_index.first].KEY < datalist[target_index.second].KEY)datalist[target_index.first].RCI=0;
				else datalist[target_index.first].LCI=0;
				
			}
			datalist[target_index.second]=datalist[newking_index];
			datalist[newking_index]=datalist[0];
			
			if(newking_index!=0)removed_indexlist[removed_indexlist_size++]=newking_index;
			else if(target_index.second!=1)removed_indexlist[removed_indexlist_size++]=target_index.second;
			else if(target_index.second==1 && newking_index==0){
				clear();
				return;
				
			}
			inserted_datalist_size--;
			
		}
		
		constexpr size_t get_newking(size_t removing_index)noexcept{
			if(datalist[datalist[removing_index].RCI].is_active==true){
				size_t prev_index=0;
				size_t current_index=datalist[removing_index].RCI;
				
				while(datalist[datalist[current_index].LCI].is_active==true){
					prev_index=current_index;
					current_index=datalist[current_index].LCI;
					
				}
				if(current_index!=datalist[removing_index].RCI){
					datalist[prev_index].LCI=datalist[current_index].RCI;
					datalist[current_index].RCI=datalist[removing_index].RCI;
					
				}
				datalist[current_index].LCI=datalist[removing_index].LCI;
				return current_index;
				
			}
			else if(datalist[datalist[removing_index].LCI].is_active==true){
				size_t prev_index=0;
				size_t current_index=datalist[removing_index].LCI;
				
				while(datalist[datalist[current_index].RCI].is_active==true){
					prev_index=current_index;
					current_index=datalist[current_index].RCI;
					
				}
				if(current_index!=datalist[removing_index].LCI){
					datalist[prev_index].RCI=datalist[current_index].LCI;
					datalist[current_index].LCI=datalist[removing_index].LCI;
					
				}
				datalist[current_index].RCI=datalist[removing_index].RCI;
				return current_index;
				
			}
			return 0;
			
			
		}
		
		
		template<typename anon_function>
		constexpr void postorder_traversal_rec(size_t current,anon_function condition)noexcept{
			if(datalist[current].is_active==false)return;
			postorder_traversal_rec(datalist[current].LCI,condition);
			postorder_traversal_rec(datalist[current].RCI,condition);
			condition(datalist[current]);
			
		}
		template<typename anon_function>
		constexpr void const_postorder_traversal_rec(size_t current,anon_function condition)const noexcept{
			if(datalist[current].is_active==false)return;
			const_postorder_traversal_rec(datalist[current].LCI,condition);
			const_postorder_traversal_rec(datalist[current].RCI,condition);
			condition(datalist[current]);
			
		}
		
		template<typename anon_function>
		constexpr void inorder_traversal_rec(size_t current,anon_function condition)noexcept{
			if(datalist[current].is_active==false)return;
			inorder_traversal_rec(datalist[current].LCI,condition);
			size_t right_child=datalist[current].RCI;
			condition(datalist[current]);
			inorder_traversal_rec(right_child,condition);
			
		}
		
		template<typename anon_function>
		constexpr void const_inorder_traversal_rec(size_t current,anon_function condition)const noexcept{
			if(datalist[current].is_active==false)return;
			const_inorder_traversal_rec(datalist[current].LCI,condition);
			size_t right_child=datalist[current].RCI;
			condition(datalist[current]);
			const_inorder_traversal_rec(right_child,condition);
			
		}
		
		template<typename anon_function>
		constexpr void preorder_traversal_rec(size_t current,anon_function condition)const noexcept{
			if(datalist[current].is_active==false)return;
			size_t left_child=datalist[current].LCI;
			size_t right_child=datalist[current].RCI;
			condition(datalist[current]);
			preorder_traversal_rec(left_child,condition);
			preorder_traversal_rec(right_child,condition);
			
		}
		template<typename anon_function>
		constexpr void const_preorder_traversal_rec(size_t current,anon_function condition)const{
			if(datalist[current].is_active==false)return;
			size_t left_child=datalist[current].LCI;
			size_t right_child=datalist[current].RCI;
			condition(datalist[current]);
			const_preorder_traversal_rec(left_child,condition);
			const_preorder_traversal_rec(right_child,condition);
			
		}
		constexpr KTP get_root()const noexcept{return datalist[1].KEY;};
		constexpr size_t size()const noexcept{return inserted_datalist_size;};
		constexpr bool empty()const noexcept{return !datalist[1].is_active;};
	
		constexpr void clear()noexcept{ 
			postorder_traversal_rec(1,[bitand](node& current){
				current=datalist[0];
			});
			inserted_datalist_size=0;
			nxt_allocatment_index=1;
			removed_indexlist_size=0;
			
		}
		constexpr compl constexpr_map()noexcept{ clear();};
		
		
	};
	
};

#endif




