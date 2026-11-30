
----
### Google Maps Response Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1708.05 | 0.0538018 | 1394.99ms | 11812 | 1280 | 16115.8 | 6595.14 | 0.203879 | 2.97625 | 13.725 | 2.58254 | 0.00758855 | 3.91551e-05 | 1.92468e-05 | 1(Win) | true |
| simdjson (ondemand) | 1616.16 | 0.0346109 | 1426.31ms | 11812 | 4890 | 28458.4 | 6970.09 | 0.157684 | 3.15031 | 14.3938 | 2.38088 | 0.00696427 | 2.70426e-05 | 8.84685e-06 | 2(Loss) | true |
