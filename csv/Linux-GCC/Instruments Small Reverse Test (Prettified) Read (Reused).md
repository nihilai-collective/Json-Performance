
----
### Instruments Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 988.766 | 0.0360212 | 1493.97ms | 7932 | 2560 | 19441.8 | 7650.49 | 0.177043 | 5.18816 | 22.9402 | 4.48626 | 0.0046124 | 1.5365e-05 | 1.03418e-06 | 1(Win) | true |
| simdjson (ondemand) | 405.129 | 0.0427853 | 2587.17ms | 7932 | 640 | 40845.9 | 18672 | 0.051839 | 12.4985 | 55.1181 | 11.0986 | 0.0360612 | 1.59559e-05 | 3.93974e-07 | 2(Loss) | true |
