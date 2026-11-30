
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 893.76 | 0.0887917 | 6756.34ms | 1834197 | 160 | 4.83187e+08 | 1.95715e+06 | 0.0367506 | 5.64155 | 22.3471 | 4.61091 | 0.0254445 | 0.0552233 | 0.000882 | 1(Win) | true |
| Jsonifier (two-stage) | 795.888 | 0.0717898 | 7515.94ms | 1834197 | 160 | 3.98322e+08 | 2.19783e+06 | 0.155593 | 6.3308 | 27.9624 | 5.45964 | 0.035268 | 0.118611 | 0.00099533 | 2(Loss) | true |
| Glaze | 765.129 | 0.174292 | 7820.53ms | 1834197 | 30 | 4.76318e+08 | 2.28618e+06 | 0.117144 | 6.54575 | 28.9938 | 5.79291 | 0.0337341 | 0.0586992 | 0.00014306 | 3(Loss) | true |
| simdjson (ondemand) | 644.751 | 0.0614597 | 9145.95ms | 1834197 | 160 | 4.44845e+08 | 2.71303e+06 | 0.0262238 | 7.81276 | 33.8336 | 5.52835 | 0.0364625 | 0.118245 | 0.00284337 | 4(Loss) | true |
