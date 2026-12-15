
// Compile-Time Associative Container Implemention - - C++ --

// Copyright (C) 2026 Saras Free Constexpr Software Foundation (SFCSF)
// This file is part of the Saras ISO C++23 Constexpr Library.
// This library is free software; you can redistribute it and/or modify it
// under the terms of the MIT License as published by Saras.
// This libraray is distributed in the hope that it will be usefull,
// but WITHOUT ANY WARRENTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE,and zero
// runtime overhead via consteval evalution.

/**@file include/constexpr-map.hpp
 * 
 * This is a Saras C++ Library Header implementing a fixed-capacity,
 * array-backed Binary Search Tree (BST) associative map usable in
 * constant expressions (constexpr/consteval).
 * 
 */
 



#ifndef CONSTEXPR_MAP_HPP
#define CONSTEXPR_MAP_HPP






/* inserting process:
 * 
 * S0:K:10:index:0;
 * S1:K:50:check(10<50) && 0's right child=null=index:1; {0:10:R:1,1:50};
 * S2:K:30:check(10<30)->(50>30) && 50's left child=null=index:2; {0:10:R:1,1:50:L:2,2:30};
 * S3:K:80:check(10<80)->(50<80) && 50's right child=null=index:3; {0:10:R:1,1:50:L:2:R:3,2:30,3:80};
 * S4:K:90:check(10<90)->(50<90)->(80<90) 80's right child=null index:4; {0:10:R:1,1:50:L:2:R:3,2:30,3:80:R:4,4:90};
 * S5:K:05:check(10>05)->0's right child=null=index:2; {0:10:R:1:L:5,1:50:L:2:R:3,2:30,3:80:R:4,4:90,5:05};
 *
 * 
 */
 
/* erasing processing:
 * 
 * erasing key:50;
 * S0: finding index process:
 * check(10<50)->R (50==50)->index=1;
 * 
 * S1: next king finding process;
 * check(datalist[1].is_right_child==true);
 * prev_index=-1,current=datalist[1].right_child_index;
 * 
 * inner loop run based: tree condition(datalist[datalist[current].left_child_index].is_active==false);
 * inner: S0: check_condition(current->left_child_index.is_active==false)break;
 * 
 * newchild=80; 
 * 
 * S2: linking process;
 * 80->left_index=50->left_index; 
 * 
 * 
 * 
 * 
 * 
 */

#include <array>
#include <cstddef>


namespace saras{
	template<typename KTP,typename VTP,size_t CAPACITY=10000>
	class constexpr_map{
		private:
		struct node{
			KTP key{};
			VTP value{};
			bool is_active=false;
			bool is_left_child_index=false;
			bool is_right_child_index=false;
			size_t left_child_index=0;
			size_t right_child_index=0;
			
			constexpr node()=default;
			constexpr node(const node& other){
				this->key=other.key;
				this->value=other.value;
				this->is_active=other.is_active;
				this->is_left_child_index=other.is_left_child_index;
				this->is_right_child_index=other.is_right_child_index;
				this->left_child_index=other.left_child_index;
				this->right_child_index=other.right_child_index;
				
			}
			constexpr node& operator =(const node& other){
				this->key=other.key;
				this->value=other.value;
				this->is_active=other.is_active;
				this->is_left_child_index=other.is_left_child_index;
				this->is_right_child_index=other.is_right_child_index;
				this->left_child_index=other.left_child_index;
				this->right_child_index=other.right_child_index;
				
				return *this;
				
			}
				
				
		};
		std::array<size_t,CAPACITY/10+10>deleted_index{};
		size_t erased_index_size=0;
		
		std::array<node,CAPACITY+1>datalist{};
		size_t size=1;
		size_t datasize=0;
		
		public:
		constexpr constexpr_map()=default;
		constexpr constexpr_map(std::initializer_list<std::pair<KTP,VTP>>initizer_list){
			if (initizer_list.size()<=datalist.size()){
		    	datasize=0;
	     		size=1;
	    		for(auto [key,value]:initizer_list)this->operator [](key)=value;
	    	}
			
		}
		constexpr constexpr_map(const constexpr_map& other){
			if(other.datalist.size()==this->datalist.size()){
		    	this->datalist=other.datalist;
		    	this->size=other.size;
	    		this->datasize=other.datasize;
	    	}
			
		}
		constexpr constexpr_map& operator =(const constexpr_map& other){
			if(other.datalist.size()==this->datalist.size()){
	    		this->datalist=other.datalist;
	    		this->size=other.size;
	    		this->datasize=other.datasize;
	    	}
			
			return *this;
			
		}
		constexpr constexpr_map& operator =(std::initializer_list<std::pair<KTP,VTP>>initial_list){
			if(initial_list.size()<=datalist.size()){
	    		size=1;datasize=0;
		    	for(auto [key,value]:initial_list)this->operator [](key)=value;
		    }
			return *this;
			
		}
		constexpr VTP& operator [](KTP key){
			if(datalist[1].is_active==false){
				datalist[1].key=key;
				datalist[1].is_active=true;
				++size;
				++datasize;
				return datalist[1].value;
				
			}
			int moving_index=1;
			int prev_index=-1;
			
			while(datalist[moving_index].is_active==true){
				if(datalist[moving_index].key==key)return datalist[moving_index].value;
				else if(datalist[moving_index].key < key){
					prev_index=moving_index;
					moving_index=datalist[moving_index].right_child_index;
					
				}
				else if(datalist[moving_index].key > key){
					prev_index=moving_index;
					moving_index=datalist[moving_index].left_child_index;
				}
				
			
			}
		
			if(erased_index_size>0){
				size_t new_index=deleted_index[erased_index_size-1];
				datalist[new_index].is_active=true;
				datalist[new_index].key=key;
				
				if(datalist[prev_index].key < key){
					datalist[prev_index].is_right_child_index=true;
					datalist[prev_index].right_child_index=new_index;
					
				}
				else if(datalist[prev_index].key > key){
					datalist[prev_index].is_left_child_index=true;
					datalist[prev_index].left_child_index=new_index;
					
				}
				--erased_index_size;
				
				++datasize;
				return datalist[new_index].value;
				
			}
			datalist[size].is_active=true;
			datalist[size].key=key;
			
			if(datalist[prev_index].key < key){
				datalist[prev_index].is_right_child_index=true;
				datalist[prev_index].right_child_index=size;
			}
			else{
				datalist[prev_index].is_left_child_index=true;
				datalist[prev_index].left_child_index=size;
				
			}
			++size;
			++datasize;
			return datalist[size-1].value;
			
		}
		constexpr bool count(KTP key){
			if(datalist[1].is_active==false)return false;
			
			size_t moving_index=1;
			while(datalist[moving_index].is_active==true){
				if(datalist[moving_index].key==key)return true;
				else if(datalist[moving_index].key < key)moving_index=datalist[moving_index].right_child_index;
				else moving_index=datalist[moving_index].left_child_index;
				
			}
			return false;
			
			
		}
		constexpr void erase(KTP key){
			if(datalist[1].is_active==false)return;
			
			size_t erasing_index=1;
			
			while(datalist[erasing_index].is_active==true){
				if(datalist[erasing_index].key == key)break;
				else if(datalist[erasing_index].key < key)erasing_index=datalist[erasing_index].right_child_index;
				else erasing_index=datalist[erasing_index].left_child_index;
				
			}
		if(datalist[erasing_index].is_active==false)return;
		int newking_index=get_newking(erasing_index);
		
		datalist[erasing_index]=datalist[newking_index];
		
		datalist[newking_index]=datalist[0];
		if(newking_index!=0)deleted_index[erased_index_size++]=newking_index;
		--datasize;
		
		}
		
		private:
		
		constexpr int get_newking(size_t erasing_index){
			
			if(datalist[erasing_index].is_right_child_index==true){
				size_t current=datalist[erasing_index].right_child_index;
				int prev_index=-1;
				
				while(datalist[datalist[current].left_child_index].is_active==true){
					prev_index=current;
					current=datalist[current].left_child_index;
				}
				if(current!=datalist[erasing_index].right_child_index){
					datalist[prev_index].left_child_index=datalist[current].right_child_index;
					datalist[prev_index].is_left_child_index=datalist[current].is_right_child_index;
					
					datalist[current].right_child_index=datalist[erasing_index].right_child_index;
					
				}
				datalist[current].left_child_index=datalist[erasing_index].left_child_index;
				datalist[current].is_left_child_index=datalist[erasing_index].is_left_child_index;
				
				return current;
				
			}
			else if(datalist[erasing_index].is_left_child_index==true){
				size_t current=datalist[erasing_index].left_child_index;
				int prev_index=-1;
				
				while(datalist[datalist[current].right_child_index].is_active==true){
					prev_index=current;
					current=datalist[current].right_child_index;
				}
				
				if(current!=datalist[erasing_index].left_child_index){
					datalist[prev_index].right_child_index=datalist[current].left_child_index;
					datalist[prev_index].is_right_child_index=datalist[current].is_left_child_index;
					
					datalist[current].left_child_index=datalist[erasing_index].left_child_index;
					datalist[current].is_left_child_index=datalist[erasing_index].is_left_child_index;
					
				}
				datalist[current].right_child_index=datalist[erasing_index].right_child_index;
				datalist[current].is_right_child_index=datalist[erasing_index].is_right_child_index;
				
				return current;
				
			}
		   return 0;
			
			
		}
		
		public: 
		
		template<typename anon_function>
		constexpr void postorder_traversal_rec(size_t current,anon_function condition){
			if(datalist[current].is_active==false)return;
			postorder_traversal_rec(datalist[current].left_child_index,condition);
			postorder_traversal_rec(datalist[current].right_child_index,condition);
			condition(datalist[current]);
			
		}
		template<typename anon_function>
		constexpr void const_postorder_traversal_rec(size_t current,anon_function condition)const{
			if(datalist[current].is_active==false)return;
			const_postorder_traversal_rec(datalist[current].left_child_index,condition);
			const_postorder_traversal_rec(datalist[current].right_child_index,condition);
			condition(datalist[current]);
			
		}
		
		template<typename anon_function>
		constexpr void inorder_traversal_rec(size_t current,anon_function condition){
			if(datalist[current].is_active==false)return;
			inorder_traversal_rec(datalist[current].left_child_index,condition);
			size_t right_child=datalist[current].right_child_index;
			condition(datalist[current]);
			inorder_traversal_rec(right_child,condition);
			
		}
		
		template<typename anon_function>
		constexpr void const_inorder_traversal_rec(size_t current,anon_function condition)const{
			if(datalist[current].is_active==false)return;
			const_inorder_traversal_rec(datalist[current].left_child_index,condition);
			size_t right_child=datalist[current].right_child_index;
			condition(datalist[current]);
			const_inorder_traversal_rec(right_child,condition);
			
		}
		
		template<typename anon_function>
		constexpr void preorder_traversal_rec(size_t current,anon_function condition){
			if(datalist[current].is_active==false)return;
			size_t left_child=datalist[current].left_child_index;
			size_t right_child=datalist[current].right_child_index;
			condition(datalist[current]);
			preorder_traversal_rec(left_child,condition);
			preorder_traversal_rec(right_child,condition);
			
		}
		template<typename anon_function>
		constexpr void const_preorder_traversal_rec(size_t current,anon_function condition)const{
			if(datalist[current].is_active==false)return;
			size_t left_child=datalist[current].left_child_index;
			size_t right_child=datalist[current].right_child_index;
			condition(datalist[current]);
			const_preorder_traversal_rec(left_child,condition);
			const_preorder_traversal_rec(right_child,condition);
			
		}
		
		
		constexpr KTP get_root(){return datalist[1].key;};
		constexpr size_t map_size(){return datasize;};
		constexpr bool empty(){return !datalist[1].is_active;};
		constexpr void clear(){ 
			postorder_traversal_rec(1,[&](node& current){
				current=datalist[0];
			});
			datasize=0;
			size=1;
			erased_index_size=0;
			
		}
		constexpr compl constexpr_map(){ clear();};
		
		
	};
	
};

#endif




