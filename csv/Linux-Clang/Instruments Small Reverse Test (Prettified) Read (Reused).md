
----
### Instruments Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 976.84 | 0.0318199 | 1501.01ms | 7932 | 2560 | 15543.7 | 7743.89 | 0.00896452 | 5.29645 | 23.7295 | 4.56052 | 0.00522286 | 1.87138e-05 | 1.77288e-06 | 1(Win) | true |
| simdjson (ondemand) | 423.324 | 0.0377178 | 2521.69ms | 7932 | 4890 | 222137 | 17869.4 | 0.0231702 | 12.1273 | 60.7185 | 10.8718 | 0.0238444 | 5.25427e-05 | 2.48534e-05 | 2(Loss) | true |
