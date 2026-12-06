
----
### Discord Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15774.4 | 1.63821 | 47.8589ms | 7376 | 4890 | 260968 | 445.932 | 0.164444 | 1(Win) | true |
| Glaze | 2512.25 | 1.36299 | 304.191ms | 7376 | 160 | 233034 | 2800 | 0.459242 | 2(Loss) | true |
| simdjson (reflection) | 357.857 | 0.0683091 | 1978.6ms | 7376 | 4890 | 881632 | 19656.7 | 0.0922498 | 3(Loss) | true |
