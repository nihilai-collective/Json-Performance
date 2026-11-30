
----
### Marine IK Reverse Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 725.978 | 0.619122 | 774.097ms | 4604 | 40 | 56083.7 | 6048 | 0.456461 | 1(Win) | true |
| simdjson (reflection) | 640.001 | 0.123812 | 817.525ms | 4604 | 4890 | 352814 | 6860.49 | 0.370521 | 2(Loss) | true |
| Jsonifier (two-stage) | 579.464 | 0.376892 | 911.381ms | 4604 | 2560 | 2.08781e+06 | 7577.2 | 1.10418 | 3(Loss) | true |
| Glaze | 471.487 | 0.265168 | 1061.15ms | 4604 | 4890 | 2.98182e+06 | 9312.48 | 0.268974 | 4(Loss) | true |
| simdjson (ondemand) | 427.712 | 0.124707 | 1204.36ms | 4604 | 4890 | 801420 | 10265.6 | 0.751791 | 5(Loss) | true |
