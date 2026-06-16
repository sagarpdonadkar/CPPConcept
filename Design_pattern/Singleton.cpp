#include<iostream>
#include<mutex>
Class Singleton
{
	private:
	Singleton()
	{
		cout<<"Object created"<<endl;
	}
	Singleton(Singleton & obj)=delete;
	Singleton operator=(Singleton & obj) = delete;
	static Singleton *instance;
	static std::mutex mtx;
	
	public:
	static Singleton* getInstance()
	{
		std::lock_guard<std::mutex> lock (mtx);
		if(instance == nullptr)
		{
			instance = new Singleton();
		}
		return instance;
	}
	
};