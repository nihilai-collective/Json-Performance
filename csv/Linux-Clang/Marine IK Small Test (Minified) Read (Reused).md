
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 953.324 | 0.258756 | 1242.16ms | 4604 | 160 | 22724.3 | 4605.69 | 0.17813 | 5.43642 | 22.7941 | 4.40313 | 0.00215573 | 5.02281e-05 | 1.22176e-05 | 1(Win) | true |
| simdjson (ondemand) | 772.05 | 0.0968591 | 1350.18ms | 4604 | 320 | 9709.83 | 5687.09 | 0.13702 | 6.62338 | 27.1712 | 4.61838 | 0.00421848 | 4.4798e-05 | 6.78758e-06 | 2(Loss) | true |
