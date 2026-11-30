
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2594.19 | 0.0933058 | 1033.9ms | 25388 | 4890 | 370835 | 9333.13 | 0.0576836 | 1.16894 | 1(Win) | true |
| Jsonifier (two-stage) | 2374.62 | 0.112491 | 1127.94ms | 25388 | 640 | 84194.4 | 10196.1 | 0.0321711 | 1.27684 | 2(Loss) | true |
| Glaze | 1699.91 | 0.0994939 | 1533.98ms | 25388 | 4890 | 981994 | 14243.1 | 0.489332 | 1.78514 | 3(Loss) | true |
| simdjson (ondemand) | 1361.98 | 0.105221 | 1889.3ms | 25388 | 2560 | 895688 | 17776.9 | 0.144159 | 2.22853 | 4(Loss) | true |
