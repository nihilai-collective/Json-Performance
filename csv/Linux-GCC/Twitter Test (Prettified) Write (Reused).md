
----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17707.8 | 0.107038 | 3895.29ms | 716365 | 4890 | 8.33922e+06 | 38580.8 | 0.61788 | 0.139706 | 1(Win) | true |
| Glaze | 4888.75 | 0.0911134 | 7207.03ms | 716365 | 1280 | 2.07514e+07 | 139745 | 0.247818 | 0.506319 | 2(Loss) | true |
| simdjson (reflection) | 548.203 | 0.390072 | 7751.47ms | 716365 | 80 | 1.89046e+09 | 1.24622e+06 | 0.217675 | 4.51585 | 3(Loss) | true |
