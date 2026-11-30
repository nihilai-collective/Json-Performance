
----
### Twitter Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15078.7 | 0.207186 | 3298.77ms | 475954 | 640 | 2.48946e+06 | 30102.4 | 1.53862 | 1(Win) | true |
| simdjson (reflection) | 12152.9 | 0.460739 | 4246.44ms | 475954 | 320 | 9.47614e+06 | 37349.6 | 0.134759 | 2(Loss) | true |
| Glaze | 4103.25 | 0.299495 | 6240.04ms | 475954 | 160 | 1.7562e+07 | 110621 | 0.255213 | 3(Loss) | true |
