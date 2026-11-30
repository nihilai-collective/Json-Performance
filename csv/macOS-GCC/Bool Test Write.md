
----
### Bool Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1467.32 | 2.35508 | 51.1122ms | 905 | 1280 | 245624 | 588.2 | 3.99576 | 1(Win) | true |
| simdjson (reflection) | 221.443 | 0.370197 | 437.855ms | 905 | 2560 | 532940 | 3897.5 | 1.19905 | 2(Loss) | true |
| Glaze | 128.644 | 0.24582 | 679.679ms | 905 | 2560 | 696292 | 6709 | 0.243852 | 3(Loss) | true |
