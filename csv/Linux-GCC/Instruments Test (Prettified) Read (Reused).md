
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3796.36 | 0.267941 | 4845.03ms | 183677 | 80 | 1.22276e+06 | 46141 | 0.109436 | 0.651771 | 1(Win) | true |
| Jsonifier | 3760.37 | 0.144804 | 4845.63ms | 183677 | 640 | 2.91198e+06 | 46582.7 | 0.0262237 | 0.658014 | 2(Loss) | true |
| simdjson (reflection) | 2724.07 | 0.0788074 | 6764.09ms | 183677 | 1280 | 3.28714e+06 | 64303.9 | 0.0814084 | 0.908498 | 3(Loss) | true |
| Glaze | 2457.72 | 0.116816 | 7379.57ms | 183677 | 320 | 2.21819e+06 | 71272.7 | 0.0991237 | 1.007 | 4(Loss) | true |
| simdjson (ondemand) | 2046.73 | 0.222614 | 8518.33ms | 183677 | 160 | 5.80783e+06 | 85584.3 | 0.111037 | 1.20927 | 5(Loss) | true |
