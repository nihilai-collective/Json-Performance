
----
### Discord Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13718 | 0.0511821 | 36.1382ms | 4857 | 1280 | 38.2297 | 337.659 | 0.223238 | 0.16583 | 1(Win) | true |
| simdjson (reflection) | 9726.97 | 0.0601516 | 50.3937ms | 4857 | 640 | 52.5117 | 476.202 | 0.0403747 | 0.240204 | 2(Loss) | true |
| Glaze | 4177.85 | 0.0986309 | 114.408ms | 4857 | 320 | 382.655 | 1108.7 | 0.109199 | 0.578254 | 3(Loss) | true |
