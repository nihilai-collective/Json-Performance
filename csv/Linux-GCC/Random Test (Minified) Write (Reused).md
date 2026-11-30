
----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13139.3 | 0.324254 | 3403.75ms | 461466 | 160 | 1.88722e+06 | 33494 | 0.102693 | 0.188242 | 1(Win) | true |
| simdjson (reflection) | 9168.16 | 0.185085 | 4770.89ms | 461466 | 2560 | 2.02067e+07 | 48001.8 | 0.111185 | 0.269856 | 2(Loss) | true |
| Glaze | 3435.11 | 0.192041 | 6377.11ms | 461466 | 320 | 1.93703e+07 | 128115 | 0.367469 | 0.720541 | 3(Loss) | true |
