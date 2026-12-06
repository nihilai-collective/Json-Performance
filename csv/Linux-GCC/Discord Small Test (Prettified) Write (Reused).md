
----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17653.2 | 0.0640124 | 42.451ms | 7376 | 640 | 41.6393 | 398.472 | 0.00548942 | 0.131272 | 1(Win) | true |
| Glaze | 4571.1 | 0.0467255 | 156.144ms | 7376 | 160 | 82.7231 | 1538.86 | 0.0203031 | 0.532249 | 2(Loss) | true |
| simdjson (reflection) | 555.988 | 0.687271 | 1278.92ms | 7376 | 80 | 604863 | 12651.9 | 0.0227187 | 4.44353 | 3(Loss) | true |
