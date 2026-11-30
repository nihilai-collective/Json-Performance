
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1880.1 | 0.507777 | 690.554ms | 11812 | 1280 | 1.18479e+06 | 5991.6 | 0.484985 | 1(Win) | true |
| Jsonifier (two-stage) | 1461.59 | 0.524949 | 866.495ms | 11812 | 640 | 1.04763e+06 | 7707.2 | 0.869019 | 2(Loss) | true |
| simdjson (reflection) | 1246.31 | 0.165769 | 989.38ms | 11812 | 4890 | 1.09777e+06 | 9038.53 | 0.376651 | 3(Loss) | true |
| Glaze | 1109.77 | 0.224176 | 1085.81ms | 11812 | 1280 | 662785 | 10150.6 | 0.516914 | 4(Loss) | true |
| simdjson (ondemand) | 760.863 | 0.181997 | 1586.94ms | 11812 | 2560 | 1.85867e+06 | 14805.3 | 0.45119 | 5(Loss) | true |
