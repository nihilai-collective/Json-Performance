
----
### Marine IK Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 954.777 | 0.183347 | 599.972ms | 4604 | 4890 | 347633 | 4598.68 | 0.416661 | 1(Win) | true |
| Jsonifier (two-stage) | 745.985 | 0.17489 | 729.281ms | 4604 | 2560 | 271256 | 5885.8 | 0.172999 | 2(Loss) | true |
| simdjson (reflection) | 644.85 | 0.157238 | 824.481ms | 4604 | 2560 | 293434 | 6808.9 | 0.338115 | 3(Loss) | true |
| Glaze | 535.813 | 0.139053 | 959.61ms | 4604 | 2560 | 332386 | 8194.5 | 0.3097 | 4(Loss) | true |
| simdjson (ondemand) | 352.351 | 0.82852 | 1202.7ms | 4604 | 640 | 6.8219e+06 | 12461.2 | 1.36461 | 5(Loss) | true |
