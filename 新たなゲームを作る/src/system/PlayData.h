#pragma once

class CPlayData
{
private:
	enum MaterialMode
	{
		Material_Slime,
		Material_Goblin,
		Material_Skull,
		Material_ROBO,

		Max_Mode_num
	};

	float m_fAttackknockback_power;
	
	float m_fAttackforwardspeed;

	float material_num[Max_Mode_num];
public:

	CPlayData(const CPlayData&) = delete;
	CPlayData& operator=(const CPlayData&) = delete;
	CPlayData(CPlayData&&) = delete;
	CPlayData& operator=(CPlayData&&) = delete;

	static CPlayData& get_instance() { return *DataInstance; }

	static void Init()
	{
		if (DataInstance != nullptr)
		{
			return;
		}
		DataInstance = new CPlayData();
	}

	static void Exit()
	{
		if (DataInstance)
		{
			delete DataInstance;

			DataInstance = nullptr;
		}
	}

	float Getmaterial_num(int index) { return material_num[index]; }

	void Setmaterial_num(int index,float Setnum) {  material_num[index] = Setnum; }

	float Getknockback_power() { return m_fAttackknockback_power; }

	void Setknockback_power( float Setpower) {  m_fAttackknockback_power = Setpower; }

	float GetAttackforwardspeed() { return m_fAttackforwardspeed; }

	void SetAttackforwardspeed(float Setspeed) { m_fAttackforwardspeed = Setspeed; }

	//instance�̎擾
	static CPlayData* Instance() { return DataInstance; }
private:

	CPlayData();
	~CPlayData();

	static CPlayData* DataInstance;
};
