
----
### Discord Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 14791.5 | 1.52238 | 50.0411ms | 7376 | 4890 | 256312 | 475.563 | 0.175653 | 1(Win) | true |
| Glaze | 2473.38 | 0.469441 | 294.532ms | 7376 | 1280 | 228156 | 2844 | 0.183176 | 2(Loss) | true |
| simdjson (reflection) | 356.066 | 0.0991048 | 2047.13ms | 7376 | 2560 | 981318 | 19755.6 | 0.0324064 | 3(Loss) | true |
