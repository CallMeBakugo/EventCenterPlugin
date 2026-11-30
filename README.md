# EventCenterPlugin

This experimental Unreal Engine plugin lets a level Blueprint respond to events published by another process. A Python bridge subscribes to Redis channels and forwards their messages to Unreal over a local WebSocket. The bridge keeps the Redis client outside the game.

## Installation

1. Install python and dependencies

```
# Windows works just as Linux,
python -m venv python

# Except for activating the venv
.\python\Scripts\Activate.ps1

# Then it's easy again,
pip install -r requirements.txt
```

2. Install the [BlueprintWebSocket](https://www.unrealengine.com/marketplace/en-US/product/blueprintwebsocket) 
plugin (paid/commercial) from the Epic/Unreal Marketplace. It's not expensive and has great documentation.

3. You need to adjust the main project's build dependencies (`ProjectName.Build.cs`) to include the following,

```
		PublicDependencyModuleNames.AddRange(new string[] { 
			// Preset dependencies
			"Core", "CoreUObject", "Engine", "InputCore", 

			"...",
			
			// EventCenter
			"BlueprintWebSocket",
			"EventCenterPlugin",
		});
```

Unfocused Audio needs to be set in Config/DefaultEngine.ini, otherwise the game won't play audio when unfocused,

```
[Audio]
UnfocusedVolumeMultiplier=1.0
```

## Usage

It's expected to wire events up in the `Level Blueprint`.

## Python testing

From the plugin directory, create an untracked `secrets.toml` with `redis_url = "redis://localhost:6379/0"` for a local Redis server. Activate the virtual environment and run `python server.py`. With Redis running locally, run `python publisher.py` in a second terminal to send messages on the `testing` channel.

## Notes

A few collected notes, since I'm still new to Unreal engine and I'm cleaning up my debug code.

To log to the game screen,

```
GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, "Message goes here");
```

Time based handling in Tick(),

```
void AEventSourceActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	float time = GetGameTimeSinceCreation();

	if (time - timerLastTime > 15.0) {
		timerLastTime = time;
		// Do the thing
	}
}
```

