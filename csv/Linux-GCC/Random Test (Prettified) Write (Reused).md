
----
### Random Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 21768.6 | 0.241786 | 3756.84ms | 837491 | 1280 | 1.00732e+07 | 36690.1 | 0.0731993 | 0.113627 | 1(Win) | true |
| Glaze | 4117.32 | 0.278533 | 5070.6ms | 837491 | 30 | 8.75799e+06 | 193984 | 0.227857 | 0.601216 | 2(Loss) | true |
| simdjson (reflection) | 523.881 | 0.234957 | 9768.46ms | 837491 | 30 | 3.84941e+08 | 1.52457e+06 | 2.25312 | 4.72558 | 3(Loss) | true |
