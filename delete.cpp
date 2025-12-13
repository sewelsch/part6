#include "catalog.h"
#include "query.h"


/*
 * Deletes records from a specified relation.
 * This function will delete all tuples in relation 
 * satisfying the predicate specified by 
 * attrName, op, and the constant attrValue. 
 * type denotes the type of the attribute. 
 * You can locate all the qualifying tuples using 
 * a filtered HeapFileScan.
 * Returns:
 * 	OK on success
 * 	an error code otherwise
 */

const Status QU_Delete(const string & relation, 
		       const string & attrName, 
		       const Operator op,
		       const Datatype type, 
		       const char *attrValue)
{
// vars
Status status;
AttrDesc attrDesc;
const char* filter;
int deletedCnt = 0;
RID nextRid;

// step 1: begin relation scan with HeapFileScan
HeapFileScan scanRel(relation, status);
if (status != OK){
	return status;
}
// step 2: if no attribute name specified, every row
// in relation is deleted
if (attrName.length() == 0){
	// step 2a: begin scan to delete all records
	status = scanRel.startScan(0,0,STRING,NULL,EQ);
	if (status != OK){
	return status;
	}
	// step 2b: while there is another record
	// satisfying the conditions (all do), delete
	while(scanRel.scanNext(nextRid)==OK){
		status = scanRel.deleteRecord();
		if (status != OK){
		return status;
		}
		// increment deleted record count
		deletedCnt+=1;
	}
	// step 2c: print number of deleted records and return 
	printf("deleted %d result tuples \n", deletedCnt);
	return OK;
}
// step 3: populate info for attribute
status = attrCat->getInfo(relation, attrName, attrDesc);
if (status != OK){
	return status;
}

// step 3: convert correct filter type
if (type == INTEGER){
	int temp = atoi(attrValue);
	filter = (char*)&temp;
}
else if (type == FLOAT){
	float temp = atof(attrValue);
	filter = (char*)&temp;
}else if (type == STRING){
	filter = attrValue;
}
// step 4: start relation scan
status = scanRel.startScan(attrDesc.attrOffset, attrDesc.attrLen, type, filter, op);
if (status != OK){
	return status;
}
// step 5: continue scanning while there is a record that matches
// the filter/requirements
while(scanRel.scanNext(nextRid)==OK){
	status = scanRel.deleteRecord();
	if (status != OK){
	return status;
	}
	// increment deleted record count
	deletedCnt+=1;
}
// step 2c: print number of total deleted records and return 
printf("deleted %d result tuples \n", deletedCnt);
return OK;
}


