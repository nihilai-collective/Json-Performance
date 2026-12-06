
----
### Random Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10326.4 | 1.5295 | 3971.26ms | 461466 | 40 | 1.69956e+07 | 42617.6 | 0.493126 | 1(Win) | true |
| simdjson (reflection) | 7734.04 | 0.425036 | 5807.88ms | 461466 | 640 | 3.74368e+07 | 56902.8 | 0.207802 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 2050.77 | 0.778099 | 5733.92ms | 461466 | 160 | 4.46105e+08 | 214597 | 5.76618 | -(Loss) | false |
