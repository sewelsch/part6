#include "catalog.h"
#include "query.h"

// forward declaration
const Status ScanSelect(const string & result, 
			const int projCnt, 
			const AttrDesc projNames[],
			const AttrDesc *attrDesc, 
			const Operator op, 
			const char *filter,
			const int reclen);

/*
 * Selects records from the specified relation.
 *
 * Returns:
 * 	OK on success
 * 	an error code otherwise
 */

const Status QU_Select(const string & result, 
		       const int projCnt, 
		       const attrInfo projNames[],
		       const attrInfo *attr, 
		       const Operator op, 
		       const char *attrValue)
{
    Status status;

    // get AttrDesc for projected attributes
    AttrDesc *projDescs = new AttrDesc[projCnt];
    int reclen = 0;

    for (int i = 0; i < projCnt; i++) {
        status = attrCat->getInfo(
            projNames[i].relName,
            projNames[i].attrName,
            projDescs[i]
        );

        if (status != OK) {
			return status;
		}

        reclen += projDescs[i].attrLen;
    }

    // get AttrDesc for selection attribute
    AttrDesc *attrDesc = NULL;
    char *filter = NULL;
    int intFilter;
    float floatFilter;

    if (attr != NULL) {
        attrDesc = new AttrDesc;
        status = attrCat->getInfo(
            attr->relName,
            attr->attrName,
            *attrDesc
        );

        if (status != OK) {
			return status;
		}

        // convert filter to proper type
        switch (attrDesc -> attrType) {
            case INTEGER:
                intFilter = atoi(attrValue);
                filter = (char *) &intFilter;
                break;

            case FLOAT:
                floatFilter = atof(attrValue);
                filter = (char *) &floatFilter;
                break;

            case STRING:
                filter = (char *) attrValue;
                break;

            default:
                return ATTRTYPEMISMATCH;
        }
    }

    status = ScanSelect(
        result,
        projCnt,
        projDescs,
        attrDesc,
        op,
        filter,
        reclen
    );

    delete[] projDescs;
    if (attrDesc) {
		delete attrDesc;
	}

    return status;
}

const Status ScanSelect(const string & result, 
#include "stdio.h"
#include "stdlib.h"
			const int projCnt, 
			const AttrDesc projNames[],
			const AttrDesc *attrDesc, 
			const Operator op, 
			const char *filter,
			const int reclen)
{
    Status status;

    string relName = projNames[0].relName;

    HeapFileScan scan(relName, status);

    if (status != OK) {
		return status;
	}

    InsertFileScan resultScan(result, status);
    if (status != OK) {
		return status;
	}

    if (attrDesc == NULL) {
        status = scan.startScan(0, 0, STRING, NULL, EQ);
    } else {
        status = scan.startScan(
			attrDesc->attrOffset,
			attrDesc->attrLen,
			(Datatype) attrDesc->attrType,
			filter,
			op
		);
    }

    if (status != OK) {
		return status;
}

    // scan loop
    RID rid;
    Record rec;

    while ((status = scan.scanNext(rid)) == OK) {
        status = scan.getRecord(rec);
        if (status != OK) {
			return status;
		}

        Record outRec;
		outRec.length = reclen;
		outRec.data = new char[reclen];

		int outOffset = 0;
		for (int i = 0; i < projCnt; i++) {
			memcpy(
				(char *)outRec.data + outOffset,
				(char *)rec.data + projNames[i].attrOffset,
				projNames[i].attrLen
			);
			outOffset += projNames[i].attrLen;
		}

		RID outRid;
		status = resultScan.insertRecord(outRec, outRid);
		delete[] (char *) outRec.data;

        if (status != OK) {
			return status;
		}
    }

    if (status != FILEEOF) {
		return status;
	}

    scan.endScan();
    return OK;
}
