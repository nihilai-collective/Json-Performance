
----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10751.2 | 0.267534 | 498.604ms | 56369 | 4890 | 875058 | 5000.17 | 2.31358 | 1(Win) | true |
| simdjson (reflection) | 9631.4 | 0.377387 | 594.179ms | 56369 | 2560 | 1.13584e+06 | 5581.5 | 0.059089 | 2(Loss) | true |
| Glaze | 2519.01 | 0.271839 | 2174.85ms | 56369 | 4890 | 1.64571e+07 | 21340.8 | 1.90092 | 3(Loss) | true |
