
----
### Marine IK Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7592.12 | 0.0479749 | 7999.93ms | 10018896 | 320 | 1.16652e+08 | 1.25851e+06 | 0.0976635 | 0.326077 | 1(Win) | true |
| Glaze | 3041.52 | 0.100947 | 9723.31ms | 9930228 | 80 | 7.90349e+08 | 3.11365e+06 | 0.248828 | 0.81392 | 2(Loss) | true |
| simdjson (reflection) | 388.889 | 0.286011 | 7375.96ms | 10018896 | 30 | 1.48141e+11 | 2.45694e+07 | 0.279089 | 6.36627 | 3(Loss) | true |
