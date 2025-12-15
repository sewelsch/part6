#include "catalog.h"
#include "query.h"


/*
 * Insert a tuple with the given attribute values (in attrList) in relation. 
 * The value of the attribute is supplied in the attrValue member of the attrInfo structure. 
 * Since the order of the attributes in attrList[] may not be the same as in the relation, 
 * you might have to rearrange them before insertion. If no value is specified for an 
 * attribute, you should reject the insertion as Minirel does not implement NULLs.
 *
 * Returns:
 * 	OK on success
 * 	an error code otherwise
 */

const Status QU_Insert(const string & relation, 
	const int attrCnt, 
	const attrInfo attrList[])
{
	// declare variables
	Status status;
	AttrDesc* attrDesc;
	int relAttrCnt;
	RID outRid;

	// step 1: open scan to search for relation
	InsertFileScan fileScan(relation, status);
	if (status != OK) {
		return status;
	}

	// step 2: get rel catalog information
	status = attrCat->getRelInfo(relation, relAttrCnt, attrDesc);
	if (status != OK) {
		return status;
	}

	// step 3: get record length
	int recLen = 0;
	for (int i = 0; i < relAttrCnt; i++) {
		recLen += attrDesc[i].attrLen;
	}

	// step 4a: init pointer
	char recData[recLen];
	Record outRec;
	outRec.data = (void*) recData;
	outRec.length = recLen;

	// step 4b: rearrange attrList values into correct order
	for (int i = 0; i < relAttrCnt; i++) {
		// find matching attribute in attrList
		for (int j = 0; j < attrCnt; j++) {

			// rearrange
			if (strcmp(attrDesc[j].attrName, attrList[i].attrName) == 0) {
                // null check
                if (attrList[i].attrValue == NULL) {
                    return ATTRNOTFOUND;
                }

				// step 4c: convert data type
				char* newAttrValue;

				if (attrList[i].attrType == INTEGER) {
					int tmpInt = atoi((char*)attrList[i].attrValue);
					newAttrValue = (char*)&tmpInt;
				} else if (attrList[i].attrType == FLOAT) {
					float tmpFloat = atof((char*)attrList[i].attrValue);
					newAttrValue = (char*)&tmpFloat;
				} else if (attrList[i].attrType == STRING) {
					newAttrValue = (char*)attrList[i].attrValue;
				}

                // match found
                memcpy(recData + attrDesc[j].attrOffset, newAttrValue, attrDesc[j].attrLen);
			}
		}
	}

	// step 5: finally insert record into table
	status = fileScan.insertRecord(outRec, outRid);
	if (status != OK) {
		return status;
	}
	return OK;
}

