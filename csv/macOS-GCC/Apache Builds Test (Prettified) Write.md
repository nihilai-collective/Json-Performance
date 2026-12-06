
----
### Apache Builds Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12083.2 | 0.471779 | 1052.82ms | 136037 | 1280 | 3.28425e+06 | 10736.8 | 0.276449 | 1(Win) | true |
| Glaze | 4661.44 | 0.0761356 | 2909.6ms | 136076 | 2560 | 1.15011e+06 | 27839.5 | 0.776622 | 2(Loss) | true |
| simdjson (reflection) | 360.289 | 0.249894 | 9217.62ms | 136037 | 1280 | 1.03641e+09 | 360086 | 1.23158 | 3(Loss) | true |
