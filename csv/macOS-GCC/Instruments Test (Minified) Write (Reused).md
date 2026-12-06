
----
### Instruments Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14231.7 | 0.22354 | 727.689ms | 108313 | 2560 | 673899 | 7258.1 | 0.958382 | 1(Win) | true |
| simdjson (reflection) | 9491.26 | 0.544011 | 1146.83ms | 108313 | 320 | 1.1217e+06 | 10883.2 | 0.0294118 | 2(Loss) | true |
| Glaze | 2144.97 | 0.216328 | 5188.6ms | 108313 | 2560 | 2.77835e+07 | 48157.1 | 0.470191 | 3(Loss) | true |
