
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2003.08 | 0.244656 | 3131.56ms | 65103 | 1280 | 7.36084e+06 | 30995.8 | 0.140314 | 1.23465 | 1(Win) | true |
| simdjson (reflection) | 1974.58 | 0.163873 | 3135.95ms | 65103 | 2560 | 6.79686e+06 | 31443.1 | 0.405154 | 1.25268 | 2(Loss) | true |
| Jsonifier (two-stage) | 1693.49 | 0.127878 | 3718.04ms | 65103 | 2560 | 5.62685e+06 | 36662.1 | 0.172572 | 1.4604 | 3(Loss) | true |
| Glaze | 1551.19 | 0.211928 | 4079.13ms | 65103 | 640 | 4.60498e+06 | 40025.4 | 0.343784 | 1.59494 | 4(Loss) | true |
| simdjson (ondemand) | 1485.47 | 0.17335 | 4252.18ms | 65103 | 1280 | 6.71945e+06 | 41796.3 | 0.187847 | 1.66555 | 5(Loss) | true |
