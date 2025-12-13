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
RID nextRid;

// step 1: begin relation scan with HeapFileScan
HeapFileScan scanRel(relation, status);
if (status != OK){
	return status;
}
// step 2: if no attrName, no filter (all records)
if (attrName.empty()){
	// step 2a: begin scan to delete all records
	status = scanRel.startScan(0,0,STRING,NULL,EQ);
	if (status != OK){
	return status;
	}
// step 2: if is attrName, get filter info
}else{

	// step 2a: populate info for attribute
	status = attrCat->getInfo(relation, attrName, attrDesc);
	if (status != OK){
		return status;
	}

	// step 2b: convert correct filter type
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
	// step 2c: start relation scan
	status = scanRel.startScan(attrDesc.attrOffset, attrDesc.attrLen, type, filter, op);
	if (status != OK){
		return status;
	}
}

// step 3: continue scanning relation while there is a record that matches
// the filter/requirements
while(scanRel.scanNext(nextRid)==OK){
	status = scanRel.deleteRecord();
	if (status != OK){
	return status;
	}
}

// step 4: return
return OK;
}


