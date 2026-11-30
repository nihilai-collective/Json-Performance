
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1530.41 | 0.0222864 | 4814.53ms | 65103 | 4890 | 399738 | 40568.8 | 0.0796514 | 3.31266 | 11.6105 | 2.2166 | 0.010632 | 9.27773e-05 | 6.67025e-05 | 1(Win) | true |
| simdjson (ondemand) | 1249.65 | 0.0296007 | 5710.03ms | 65103 | 2560 | 553693 | 49683.5 | 0.128803 | 4.05535 | 14.7394 | 2.85516 | 0.0162068 | 9.87798e-05 | 6.92772e-05 | 2(Loss) | true |
