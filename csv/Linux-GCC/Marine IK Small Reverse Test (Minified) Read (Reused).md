
----
### Marine IK Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 438.751 | 0.140655 | 1802.74ms | 4604 | 80 | 15850.1 | 10007.3 | 0.0214797 | 11.7785 | 54.3073 | 11.5817 | 0.0124674 | 7.05908e-05 | 2.17202e-05 | 1(Win) | true |
| simdjson (ondemand) | 261.569 | 0.261869 | 2517.23ms | 4604 | 40 | 77290.6 | 16786.1 | 0.18462 | 19.7116 | 98.6796 | 20.5854 | 0.0202921 | 9.2311e-05 | 5.43006e-05 | 2(Loss) | true |
