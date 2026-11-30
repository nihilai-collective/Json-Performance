
----
### Discord Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25492.8 | 0.206532 | 362.965ms | 94370 | 4890 | 259964 | 3530.34 | 0.0596638 | 0.0963688 | 1(Win) | true |
| Glaze | 5631.42 | 0.178693 | 1602.11ms | 94370 | 640 | 521948 | 15981.5 | 0.0753724 | 0.43889 | 2(Loss) | true |
| simdjson (reflection) | 519.393 | 0.109291 | 8943.1ms | 94370 | 640 | 2.29522e+07 | 173276 | 0.376215 | 4.76573 | 3(Loss) | true |
