
----
### Marine IK Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7557.58 | 0.0544353 | 8077.27ms | 10018896 | 80 | 3.78901e+07 | 1.26426e+06 | 0.101108 | 0.327579 | 1(Win) | true |
| Glaze | 3954.65 | 0.106895 | 7468.12ms | 9930228 | 40 | 2.62104e+08 | 2.3947e+06 | 0.164674 | 0.626034 | 2(Loss) | true |
| simdjson (reflection) | 302.009 | 2.5168 | 9465.5ms | 10018896 | 30 | 1.90204e+13 | 3.16374e+07 | 0.216367 | 8.19774 | 3(Loss) | true |
