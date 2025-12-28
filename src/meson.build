sources = [
	'main.cpp',
	'application/application.cpp',
	'application/path.cpp',
	'application/process.cpp',
	'application/program_options.cpp',
	'file/detect_mime.cpp',
	'file/file.cpp',
	'file/parse_date.cpp',
	'file/photo.cpp',
	'file/video.cpp'
]

dependencies = [
	dependency('boost'),
	dependency(
		'boost',
		modules: [
			'program_options'
		]
	),
	dependency('exiv2'),
	dependency('libmagic'),
	dependency('libmediainfo')
]

include_directories = [
	include_directories('../include')
]

executable(
	'metadata-to-csv',
	sources,
	dependencies: dependencies,
	include_directories: include_directories,
	install: true,
)