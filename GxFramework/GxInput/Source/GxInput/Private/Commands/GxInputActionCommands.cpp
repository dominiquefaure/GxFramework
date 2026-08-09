#include "Commands/GxInputActionCommands.h"

void UGxInputActionCommands::ExecuteCommands(AActor* Target)
{
	for (UGxInputCommand* Comp : Commands )
	{
		if (Comp)
		{
			Comp->OnExecuted(Target);
		}
	}
}