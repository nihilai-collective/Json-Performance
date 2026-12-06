
----
### Random Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17043.6 | 1.41216 | 54.388ms | 9255 | 4890 | 261520 | 517.863 | 0.128267 | 1(Win) | true |
| Glaze | 2975.21 | 0.314755 | 311.415ms | 9255 | 1280 | 111602 | 2966.6 | 0.356039 | 2(Loss) | true |
| simdjson (reflection) | 344.788 | 0.0955464 | 2607.08ms | 9255 | 2560 | 1.5315e+06 | 25599.1 | 0.169433 | 3(Loss) | true |
