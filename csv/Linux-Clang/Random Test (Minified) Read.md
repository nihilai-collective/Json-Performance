
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13079.5 | 0.0586686 | 4051.41ms | 461466 | 30 | 11690.5 | 33647.3 | 0.0665287 | 0.387144 | 2.10669 | 0.147573 | 0.000160503 | 3.0916e-05 | 2.98325e-05 | 1(Win) | true |
| simdjson (stage-1) | 11437.9 | 0.0306838 | 4557.15ms | 461466 | 1280 | 178409 | 38476.3 | 0.0457085 | 0.443554 | 2.14087 | 0.0920285 | 2.35273e-05 | 2.27417e-05 | 3.13708e-06 | 2(Loss) | true |
