
----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3095.68 | 6.41473 | 37.9469ms | 905 | 640 | 204702 | 278.8 | 2.19941 | 1(Win) | true |
| simdjson (reflection) | 2307.07 | 2.5678 | 49.097ms | 905 | 2560 | 236231 | 374.1 | 1.76823 | 2(Loss) | true |
| Glaze | 725.151 | 0.720115 | 133.443ms | 905 | 2560 | 188054 | 1190.2 | 2.10561 | 3(Loss) | true |
