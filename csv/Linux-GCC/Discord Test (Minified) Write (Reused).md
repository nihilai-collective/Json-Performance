
----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17302.4 | 0.0925543 | 316.862ms | 56369 | 40 | 330.767 | 3106.95 | 0.115466 | 0.141901 | 1(Win) | true |
| simdjson (reflection) | 14632.1 | 0.049088 | 370.712ms | 56369 | 40 | 130.1 | 3673.95 | 0.0349184 | 0.168052 | 2(Loss) | true |
| Glaze | 6009.04 | 0.110352 | 901.434ms | 56369 | 2560 | 249501 | 8946.14 | 0.00708618 | 0.410826 | 3(Loss) | true |
