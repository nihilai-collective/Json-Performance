
----
### Canada Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2018.63 | 0.177946 | 8866.61ms | 5212421 | 30 | 5.76055e+08 | 2.46254e+06 | 0.0345689 | 2.49961 | 11.7866 | 2.14539 | 0.0100589 | 0.0912301 | 0.000932164 | 1(Win) | true |
| simdjson (ondemand) | 1757.29 | 0.262445 | 9937.06ms | 5212421 | 30 | 1.65343e+09 | 2.82875e+06 | 0.351439 | 2.86743 | 13.06 | 2.16851 | 0.00995397 | 0.111 | 0.00156451 | 2(Loss) | true |
