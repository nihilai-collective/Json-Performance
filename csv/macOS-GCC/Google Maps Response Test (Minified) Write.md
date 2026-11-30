
----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | 8815.78 | 0.994858 | 137.491ms | 11812 | 1280 | 206851 | 1277.8 | 5.46385 | -(Tie) | false |
| simdjson (reflection) STATISTICAL TIE | 8689.29 | 1.03906 | 144.844ms | 11812 | 1280 | 232258 | 1296.4 | 0.674226 | 1(Tie) | true |
| Glaze | 1718.45 | 0.329773 | 653.408ms | 11812 | 1280 | 598153 | 6555.2 | 0.0365988 | 3(Loss) | true |
