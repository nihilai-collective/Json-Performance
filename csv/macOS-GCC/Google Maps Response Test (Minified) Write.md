
----
### Google Maps Response Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11038 | 0.292612 | 105.155ms | 11812 | 4890 | 43607.2 | 1020.54 | 0.093511 | 1(Win) | true |
| simdjson (reflection) | 9061.13 | 2.72558 | 142.68ms | 11812 | 160 | 183704 | 1243.2 | 0.384615 | 2(Loss) | true |
| Glaze | 1911.36 | 0.319084 | 600.961ms | 11812 | 320 | 113167 | 5893.6 | 0.0135722 | 3(Loss) | true |
