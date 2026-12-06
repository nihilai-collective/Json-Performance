
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1561.35 | 0.0223507 | 4723.73ms | 65103 | 4890 | 386268 | 39764.9 | 0.318737 | 3.28458 | 11.4192 | 2.12786 | 0.0105108 | 3.9943e-05 | 1.68178e-05 | 1(Win) | true |
| simdjson (ondemand) | 1260.75 | 0.0613846 | 5691ms | 65103 | 640 | 584850 | 49246.2 | 0.126645 | 4.02949 | 14.7266 | 2.86096 | 0.0158027 | 7.08253e-05 | 3.88807e-05 | 2(Loss) | true |
