
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1520.52 | 0.174048 | 7305.93ms | 7351818 | 80 | 5.15269e+09 | 4.61108e+06 | 0.3485 | 3.32867 | 14.0941 | 2.89766 | 0.0108112 | 0.179238 | 0.00426436 | 1(Win) | true |
| simdjson (ondemand) | 997.983 | 0.175055 | 5086.82ms | 7351818 | 30 | 4.53747e+09 | 7.02541e+06 | 0.0712827 | 5.12653 | 25.2473 | 4.92378 | 0.010212 | 0.4305 | 0.00168591 | 2(Loss) | true |
