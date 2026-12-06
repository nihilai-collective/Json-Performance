
----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7606.67 | 0.0850589 | 7965.49ms | 10018896 | 320 | 3.65292e+08 | 1.2561e+06 | 0.0784806 | 0.325451 | 1(Win) | true |
| Glaze | 3949.91 | 0.107251 | 7481.2ms | 9930228 | 40 | 2.64487e+08 | 2.39757e+06 | 0.0722657 | 0.62679 | 2(Loss) | true |
| simdjson (reflection) | 274.233 | 2.19382 | 10560.3ms | 10018896 | 30 | 1.75276e+13 | 3.48418e+07 | 0.0233781 | 9.02806 | 3(Loss) | true |
