
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1896.28 | 0.0433636 | 1132.72ms | 8150 | 4890 | 15448 | 4098.79 | 0.0617454 | 2.69984 | 10.8957 | 1.97607 | 0.00256078 | 3.03863e-05 | 8.85744e-06 | 1(Win) | true |
| simdjson (ondemand) | 1659.61 | 0.120227 | 1193.7ms | 8150 | 640 | 20290.4 | 4683.3 | 0.227186 | 3.11153 | 12.3688 | 2.09558 | 0.00254275 | 4.73543e-05 | 1.80215e-05 | 2(Loss) | true |
