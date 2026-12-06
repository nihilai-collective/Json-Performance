
----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 18757.4 | 0.0920696 | 1099.86ms | 213963 | 4890 | 490539 | 10878.4 | 0.526077 | 1(Win) | true |
| Glaze | 2667.69 | 0.0588618 | 7721.01ms | 213963 | 2560 | 5.18937e+06 | 76489.9 | 0.0113753 | 2(Loss) | true |
| simdjson (reflection) | 315.98 | 0.499473 | 7732.75ms | 213963 | 40 | 4.16143e+08 | 645773 | 0.596188 | 3(Loss) | true |
