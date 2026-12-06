
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2271.79 | 0.227878 | 2806.49ms | 65103 | 640 | 2.48227e+06 | 27329.6 | 0.469447 | 1.08875 | 1(Win) | true |
| simdjson (reflection) | 2248.19 | 0.308064 | 2686.35ms | 65103 | 160 | 1.15807e+06 | 27616.4 | 0.00887075 | 1.10016 | 2(Loss) | true |
| Jsonifier (two-stage) | 1997.46 | 0.063425 | 3137.34ms | 65103 | 4890 | 1.90054e+06 | 31083.1 | 0.101932 | 1.23823 | 3(Loss) | true |
| Glaze | 1853.44 | 0.0866854 | 3379.71ms | 65103 | 2560 | 2.15862e+06 | 33498.3 | 0.133187 | 1.33476 | 4(Loss) | true |
| simdjson (ondemand) | 1591.56 | 0.0856939 | 3911.01ms | 65103 | 2560 | 2.86085e+06 | 39010.1 | 0.103415 | 1.55455 | 5(Loss) | true |
