#include "SpiderLeg.cpp"

#define Knee_Up_Base 60
#define Knee_Down_Base 45
#define HipF_Base -20
#define HipM_Base 0
#define HipB_Base 20
#define Ankle_Base 45

class Spider
{
	typedef enum
	{
		LEG_RF,
		LEG_RM,
		LEG_RB,
		LEG_LF,
		LEG_LM,
		LEG_LB,
		LEG_NUM
	} LEG_ID;

	typedef enum
	{
		TRIPOD1, // RF LM RB
		TRIPOD2, // LF RM LB
		TRIPOD_NUM
	} TRIPOD_ID;

	typedef enum
	{
		FWD,
		BACK
	} DIR;

	SpiderLeg *m_szLeg[LEG_NUM];

	TRIPOD_ID lastStep;
	DIR lastDir;
	MMap *_mmio;

public:
	Spider()
	{
		_mmio = new MMap();
		int szMotorID[] = {
			/* LEG_RF */ 0, 1, 2,
			/* LEG_RM */ 3, 4, 5,
			/* LEG_RB */ 6, 7, 8,
			/* LEG_LF */ 9, 10, 11,
			/* LEG_LM */ 12, 13, 14,
			/* LEG_LB */ 15, 16, 17};

		for (int i = 0; i < LEG_NUM; i++)
		{
			// Reverse the angles on all of the RHS motors
			m_szLeg[i] = new SpiderLeg(_mmio, szMotorID[i * 3], szMotorID[i * 3 + 1], szMotorID[i * 3 + 2], i == LEG_RF || i == LEG_RB || i == LEG_RM);
		}
		lastStep = TRIPOD2;
		lastDir = FWD;
	}

	~Spider()
	{
		for (int i = 0; i < LEG_NUM; i++)
			delete m_szLeg[i];
	}

	void Init()
	{
		//// Init -- The servo angle needs to be explicitly set to 0.0 to enable.
		for (int i = 0; i < LEG_NUM; i++)
		{
			m_szLeg[i]->MoveJoint(SpiderLeg::Hip, 0.0);
			// WaitReady();
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, 0.0);
			// WaitReady();
			m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, 0.0);
			// WaitReady();
		}
		WaitReady();
	}

	bool WaitReady()
	{
		bool bReady = false;
		while (!bReady)
			bReady = IsReady();
		return bReady;
	}

	bool IsReady()
	{
		bool bReady = true;
		for (int i = 0; i < LEG_NUM && bReady; i++)
			if (!m_szLeg[i]->IsReady())
				bReady = false;
		return bReady;
	}

	void MoveForward()
	{
		// Check if the last step was TRIPOD2 moving forward or TRIPOD1 moving backward
		if ((lastStep == TRIPOD2 && lastDir == FWD) || (lastStep == TRIPOD1 && lastDir == BACK))
		{
			// Lift the knees of TRIPOD1 to raise its legs
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady(); // Wait until the movement is complete
	
			// Move the hips of TRIPOD1 forward and TRIPOD2 backward
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base + 20, HipM_Base + 20, HipB_Base + 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - 20, HipM_Base - 20, HipB_Base - 20);
			WaitReady(); // Wait until the movement is complete
	
			// Lower the knees of TRIPOD1 to place its legs back on the ground
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady(); // Wait until the movement is complete
	
			// Update the last step to TRIPOD1
			lastStep = TRIPOD1;
		}
		else
		{
			// Lift the knees of TRIPOD2 to raise its legs
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady(); // Wait until the movement is complete
	
			// Move the hips of TRIPOD1 backward and TRIPOD2 forward
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base - 20, HipM_Base - 20, HipB_Base - 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + 20, HipM_Base + 20, HipB_Base + 20);
			WaitReady(); // Wait until the movement is complete
	
			// Lower the knees of TRIPOD2 to place its legs back on the ground
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady(); // Wait until the movement is complete
	
			// Update the last step to TRIPOD2
			lastStep = TRIPOD2;
		}
		// Update the last direction to FWD
		lastDir = FWD;
	}

	/**
	 * This function controls the movement of the spider robot to move it backward.
	 * It alternates between two tripod configurations (TRIPOD1 and TRIPOD2) to
	 * make the backward movement.
	 */
	void MoveBackward()
	{
		// check if the last step was TRIPOD1 moving backward or TRIPOD2 moving forward
		if ((lastStep == TRIPOD1 && lastDir == BACK) || (lastStep == TRIPOD2 && lastDir == FWD))
		{
			// lifts the knees of TRIPOD2 to raise its legs
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady(); 

			// moves the hips of TRIPOD1 forward and TRIPOD2 backward
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base + 20, HipM_Base + 20, HipB_Base + 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - 20, HipM_Base - 20, HipB_Base - 20);
			WaitReady();
	
			// lowers the knees of TRIPOD2 to place its legs back on the ground
			MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
	
			// updates the last step to TRIPOD2
			lastStep = TRIPOD2;
		}
		else
		{
			// lifts the knees of TRIPOD1 to raise its legs
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
			WaitReady(); 
	
			// moves the hips of TRIPOD1 backward and TRIPOD2 forward
			MoveTripod(TRIPOD1, SpiderLeg::Hip, HipF_Base - 20, HipM_Base - 20, HipB_Base - 20);
			MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + 20, HipM_Base + 20, HipB_Base + 20);
			WaitReady();
	
			// ;pwers the knees of TRIPOD1 to place its legs back on the ground
			MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
			WaitReady();
	
			// updates the last step to TRIPOD1
			lastStep = TRIPOD1;
		}
		// Update the last direction to BACK
		lastDir = BACK;
	}

	/**
	 * This function performs a sequence of movements to rotate the spider robot to the left.
	 * It lifts and lowers the knees of the legs in two tripods (TRIPOD1 and TRIPOD2),
	 * and moving the hips forward and backward to rotate it.
	 */
		void TurnLeft()
	{
		// lifts the knees of TRIPOD2 to raise its legs
		MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
		WaitReady();
	
		// moves the hips of TRIPOD2 to create a left turn motion
		MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - 20, HipM_Base + 20, HipB_Base - 20);
		WaitReady();
	
		// lowers the knees of TRIPOD2 to place its legs back on the ground
		MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
		WaitReady(); 
	
		// lifts the knees of TRIPOD1 to raise the other set of legs
		MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
		WaitReady(); 
	
		// returns the hips of TRIPOD2 to the original position
		MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + 20, HipM_Base - 20, HipB_Base + 20);
		WaitReady();
	
		// lowers the knees of TRIPOD1 to place its legs back on the ground
		MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
	}

	/**
	 * This function performs a sequence of movements to turn the spider robot to the right.
	 * It lifts the knees of both tripods, moves the hips of TRIPOD1 backward and TRIPOD2 forward
	 * to rotate it, and then lowers the knees of both tripods.
	 */
	void TurnRight()
	{
		// lifts the knees of TRIPOD2 to raise its legs
		MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
		WaitReady();
	
		// moves the hips of TRIPOD2 to create a right turn motion
		MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base + 20, HipM_Base - 20, HipB_Base + 20);
		WaitReady(); 
	
		// lowers the knees of TRIPOD2 to place its legs back on the ground
		MoveTripod(TRIPOD2, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
		WaitReady();
	
		// lifts the knees of TRIPOD1 to raise the other set of legs
		MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Up_Base, Knee_Up_Base, Knee_Up_Base);
		WaitReady(); 
	
		// returns the hips of TRIPOD2 to the original position
		MoveTripod(TRIPOD2, SpiderLeg::Hip, HipF_Base - 20, HipM_Base + 20, HipB_Base - 20);
		WaitReady(); 
	
		// lowers the knees of TRIPOD1 to place its legs back on the ground
		MoveTripod(TRIPOD1, SpiderLeg::Knee, Knee_Down_Base, Knee_Down_Base, Knee_Down_Base);
	}

	void MoveTripod(TRIPOD_ID Tripod, SpiderLeg::JOINT_ID Joint, float AngleF, float AngleM, float AngleB)
	{
		if (Tripod == 0)
		{
			m_szLeg[LEG_RF]->MoveJoint(Joint, AngleF);
			m_szLeg[LEG_LM]->MoveJoint(Joint, AngleM);
			m_szLeg[LEG_RB]->MoveJoint(Joint, AngleB);
		}
		else
		{
			m_szLeg[LEG_LF]->MoveJoint(Joint, AngleF);
			m_szLeg[LEG_RM]->MoveJoint(Joint, AngleM);
			m_szLeg[LEG_LB]->MoveJoint(Joint, AngleB);
		}
	}

	void Standup()
	{
		bool bSuccess;

		//// Stand up  -- Adjust Hip
		float fszJoin0Angle[] = {HipF_Base, 0, HipB_Base,
								HipF_Base, 0, HipB_Base};
		for (int i = 0; i < LEG_NUM; i++)
			m_szLeg[i]->MoveJoint(SpiderLeg::Hip, fszJoin0Angle[i]);

		bSuccess = WaitReady();

		//// Stand up  -- Initialize Knee and Ankle first to avoid jitter
		const float InitialKneeAngle = 90.0;
		const float AnkleAngle = 45.0;
		for (int i = 0; i < LEG_NUM; i++)
		{
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, InitialKneeAngle);
			m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, AnkleAngle);
		}
		bSuccess = WaitReady();

		//// Stand up  -- Gradually adjust Knee
		float KneeAngle = InitialKneeAngle;
		while (bSuccess && KneeAngle >= 45.0)
		{
			for (int i = 0; i < LEG_NUM; i++)
			{
				m_szLeg[i]->MoveJoint(SpiderLeg::Knee, KneeAngle);
				m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, AnkleAngle);
			}
			bSuccess = WaitReady();
			KneeAngle -= 5.0;
		}

		if (bSuccess)
			Reset();
	}


	void Reset()
	{
		float fszJoin0Angle[] = {HipF_Base, 0, HipB_Base,
								 HipF_Base, 0, HipB_Base};

		////////////////////////
		////Reset Hip Knee ankle
		for (int i = 0; i < LEG_NUM - 3; i++)
		{
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, Knee_Up_Base);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Knee, Knee_Up_Base);
			m_szLeg[i]->MoveJoint(SpiderLeg::Hip, fszJoin0Angle[i]);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Hip, fszJoin0Angle[LEG_NUM - i - 1]);
			m_szLeg[i]->MoveJoint(SpiderLeg::Ankle, Ankle_Base);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Ankle, Ankle_Base);
			WaitReady();
			m_szLeg[i]->MoveJoint(SpiderLeg::Knee, Knee_Down_Base);
			m_szLeg[LEG_NUM - i - 1]->MoveJoint(SpiderLeg::Knee, Knee_Down_Base);
			WaitReady();
		}
	}
};