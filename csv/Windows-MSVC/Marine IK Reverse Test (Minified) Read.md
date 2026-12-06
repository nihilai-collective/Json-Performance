
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 563.355 | 0.590177 | 9837.48ms | 1834197 | 80 | 2.68647e+10 | 3.10502e+06 | 0.743818 | 4.39472 | 1(Win) | true |
| Jsonifier (two-stage) | 519.916 | 1.08549 | 5150.75ms | 1834197 | 30 | 4.00129e+10 | 3.36444e+06 | 0.102549 | 4.76181 | 2(Loss) | true |
| Glaze | 173.052 | 0.518938 | 7167.98ms | 1834197 | 40 | 1.10061e+11 | 1.01081e+07 | 0.294448 | 14.3068 | 3(Loss) | true |
| simdjson (ondemand) | 112.377 | 1.08083 | 10896.7ms | 1834197 | 30 | 8.49139e+11 | 1.55657e+07 | 0.0593474 | 22.0315 | 4(Loss) | true |
