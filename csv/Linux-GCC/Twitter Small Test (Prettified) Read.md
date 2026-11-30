
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2536.62 | 0.0479156 | 148.064ms | 3808 | 320 | 150.587 | 1431.67 | 0.010258 | 0.957205 | 1(Win) | true |
| simdjson (reflection) | 2374.21 | 0.267222 | 155.33ms | 3808 | 30 | 501.214 | 1529.6 | 0.0850618 | 1.0237 | 2(Loss) | true |
| Jsonifier (two-stage) | 2172.77 | 0.12722 | 172.043ms | 3808 | 80 | 361.714 | 1671.41 | 0.0501324 | 1.12092 | 3(Loss) | true |
| Glaze | 2047.89 | 0.0856422 | 180.517ms | 3808 | 30 | 69.1954 | 1773.33 | 0.0526593 | 1.19029 | 4(Loss) | true |
| simdjson (ondemand) | 1423.19 | 0.14109 | 258.251ms | 3808 | 80 | 1036.94 | 2551.72 | 0.6966 | 1.72183 | 5(Loss) | true |
