
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 18435.7 | 0.0441498 | 990.679ms | 53331 | 1280 | 1898.92 | 2758.8 | 0.0244329 | 0.283678 | 1.45394 | 0.0849413 | 3.82634e-05 | 2.54894e-06 | 0 | 1(Win) | true |
| simdjson (stage-1) | 15517.7 | 0.0122155 | 1077.36ms | 53331 | 640 | 102.59 | 3277.57 | 0.039886 | 0.336146 | 1.74743 | 0.0651966 | 3.67399e-05 | 2.98841e-06 | 5.27367e-07 | 2(Loss) | true |
