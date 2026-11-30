
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2266.93 | 0.0321618 | 4011.55ms | 83958 | 2560 | 330345 | 35320.2 | 0.113121 | 1.33981 | 1(Win) | true |
| Glaze | 2173.82 | 0.0687265 | 4149.28ms | 83958 | 1280 | 820234 | 36833.2 | 0.144652 | 1.39725 | 2(Loss) | true |
| Jsonifier (two-stage) | 2077.72 | 0.0609673 | 4321.39ms | 83958 | 2560 | 1.41314e+06 | 38536.8 | 0.00618359 | 1.46183 | 3(Loss) | true |
| simdjson (ondemand) | 1468.66 | 0.0578353 | 5883.32ms | 83958 | 2560 | 2.5451e+06 | 54518 | 0.0656033 | 2.06848 | 4(Loss) | true |
