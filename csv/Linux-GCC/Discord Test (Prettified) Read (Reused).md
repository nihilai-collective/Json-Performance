
----
### Discord Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3451.82 | 0.271393 | 2700.63ms | 83958 | 320 | 1.26816e+06 | 23196 | 1.55105 | 0.716452 | 1(Win) | true |
| Jsonifier (two-stage) | 3399.27 | 0.0538507 | 2708.23ms | 83958 | 4890 | 786765 | 23554.7 | 0.112869 | 0.727492 | 2(Loss) | true |
| simdjson (reflection) | 2631.12 | 0.0885855 | 3357.86ms | 83958 | 4890 | 3.55367e+06 | 30431.4 | 0.16164 | 0.940119 | 3(Loss) | true |
| simdjson (ondemand) | 2480.62 | 0.184677 | 3607.6ms | 83958 | 320 | 1.13705e+06 | 32277.7 | 0.0321036 | 0.997237 | 4(Loss) | true |
| Glaze | 2312.66 | 0.128132 | 3872ms | 83958 | 640 | 1.2595e+06 | 34621.9 | 0.72074 | 1.06971 | 5(Loss) | true |
