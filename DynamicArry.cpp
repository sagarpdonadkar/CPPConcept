#include<iostream>

Class DynaArray
{
	public:
	int **arr;
	int row;
	int col;
	
	DynaArray( int rowVal, int colVal)
	{
		row = rowVal;
		col = colVal;
		arr = new *int[rowVal];
		if(arr == NULL)
		{
			exit(0);
		}
		for(int i = 0;i<rowVal; i++)
		{
			arr[i] =  new int[colVal];
			if(arr[i] == NULL)
			{
				exit(0);
			}
		}
	}
	
	DynaArray(const DynaArray &obj)
	{
		col = obj.col;
		row = obj.row;
		
		arr = new *int[obj.row];
		if(arr == NULL)
		{
			exit(0);
		}
		for(int i = 0;i<obj.row; i++)
		{
			arr[i] =  new int[obj.colVal];
			if(arr[i] == NULL)
			{
				exit(0);
			}
		}
		
		for(int i = 0; i<row; i++)
		{
			for(int j =0; j<col; j++)
			{
				arr[i][j] = obj.arr[i][j];
			}
		}
		
	}
	
	void operator = (const DynaArray &obj)
	{
		if(arr == NULL)
		{
			delete [][]arr;
			arr = NULL;
		}
		
		arr = new *int[obj.rowVal];
		if(arr == NULL)
		{
			exit(0);
		}
		for(int i = 0;i<obj.rowVal; i++)
		{
			arr[i] =  new int[obj.colVal];
			if(arr[i] == NULL)
			{
				exit(0);
			}
		}
		
		for(int i = 0; i<rowVal; i++)
		{
			for(int j =0; j<colVal; j++)
			{
				arr[i][j] = obj.arr[i][j];
			}
		}
		
	}

	void setValue(int value, int rowPos, int colPos)
	{
		arr[rowPos][colPos] = value;
	}
	
	int getValue(int rowPos, int colPos)
	{
		if(arr[rowPos][colPos] != NULL)
		{
			return arr[rowPos][colPos];
		}
		return 0;
	}

	void transpose(int rowPos, int colPos)
	{
		if(rowPos < col && colPos < row)
		{
			int temp = arr[rowPos][colPos];
			arr[rowPos][colPos] = arr[colPos][rowPos];
			arr[colPos][rowPos] = temp;
		}
	}

	~DynaArray()
	{
		delete [][]arr;
		arr = NULL;
	}
	
};


void main()
{
	DynaArray obj(2,3);
	DynaArray obj2(2,3);
	
	
	obj2.setValue(10, 1,0);
	
	obj = obj2; // obj.=(obj2);
	
}