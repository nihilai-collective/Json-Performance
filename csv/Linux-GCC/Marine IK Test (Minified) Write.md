
----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1588.71 | 0.0556159 | 7307.08ms | 1922245 | 160 | 6.58937e+07 | 1.15389e+06 | 0.0121103 | 1.55833 | 1(Win) | true |
| simdjson (reflection) | 1047.7 | 0.0543377 | 5461.49ms | 1922245 | 80 | 7.23159e+07 | 1.74973e+06 | 0.141138 | 2.36303 | 2(Loss) | true |
| Glaze | 935.957 | 0.0817854 | 5974.52ms | 1833577 | 30 | 7.00421e+07 | 1.86829e+06 | 0.170543 | 2.64514 | 3(Loss) | true |
