
----
### Instruments Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 17096 | 0.278551 | 606.65ms | 108313 | 1280 | 362568 | 6042.07 | 0.301741 | 0.144166 | 1(Win) | true |
| simdjson (reflection) | 14236.4 | 0.0395217 | 742.827ms | 108313 | 40 | 328.922 | 7255.73 | 0.189519 | 0.173299 | 2(Loss) | true |
| Glaze | 2661.55 | 0.350575 | 4126.18ms | 108313 | 40 | 740481 | 38810.2 | 0.0246652 | 0.929568 | 3(Loss) | true |
