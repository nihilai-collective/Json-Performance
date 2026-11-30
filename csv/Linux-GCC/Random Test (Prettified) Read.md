
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14841.2 | 0.151804 | 5429.15ms | 728486 | 40 | 201991 | 46811.6 | 0.00858124 | 0.345581 | 1.8134 | 0.0990672 | 0.00015467 | 4.87312e-06 | 3.98086e-06 | 1(Win) | true |
| simdjson (stage-1) | 13642.6 | 0.0218552 | 5832.43ms | 728486 | 2560 | 317104 | 50924.4 | 0.121991 | 0.373294 | 1.97425 | 0.0748896 | 0.000175665 | 0.000181016 | 1.93198e-06 | 2(Loss) | true |
