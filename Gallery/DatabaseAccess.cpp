#include "DatabaseAccess.h"

DatabaseAccess::DatabaseAccess(const std::string& dbFile)
    : m_db(nullptr), m_dbFile(dbFile)
{
}

DatabaseAccess::~DatabaseAccess()
{
    close();
}

bool DatabaseAccess::open()
{
    if (sqlite3_open(m_dbFile.c_str(), &m_db) != SQLITE_OK)
    {
        std::cout << "Failed to open database!" << std::endl;
        return false;
    }

	sqlite3_exec(m_db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);// Enable foreign key constraints

    const char* createUsers =
        "CREATE TABLE IF NOT EXISTS USERS ("
        "ID INTEGER PRIMARY KEY NOT NULL,"
        "NAME TEXT NOT NULL);";

    const char* createAlbums =
        "CREATE TABLE IF NOT EXISTS ALBUMS ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "NAME TEXT NOT NULL,"
        "CREATION_DATE TEXT NOT NULL,"
        "USER_ID INTEGER NOT NULL,"
        "FOREIGN KEY(USER_ID) REFERENCES USERS(ID) ON DELETE CASCADE);";

    const char* createPictures =
        "CREATE TABLE IF NOT EXISTS PICTURES ("
        "ID INTEGER PRIMARY KEY NOT NULL,"
        "NAME TEXT NOT NULL,"
        "LOCATION TEXT NOT NULL,"
        "CREATION_DATE TEXT NOT NULL,"
        "ALBUM_ID INTEGER NOT NULL,"
        "FOREIGN KEY(ALBUM_ID) REFERENCES ALBUMS(ID) ON DELETE CASCADE);";

    const char* createTags =
        "CREATE TABLE IF NOT EXISTS TAGS ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "PICTURE_ID INTEGER NOT NULL,"
        "USER_ID INTEGER NOT NULL,"
        "FOREIGN KEY(PICTURE_ID) REFERENCES PICTURES(ID) ON DELETE CASCADE,"
        "FOREIGN KEY(USER_ID) REFERENCES USERS(ID) ON DELETE CASCADE);";

    char* errMsg = nullptr;

    sqlite3_exec(m_db, createUsers, nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, createAlbums, nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, createPictures, nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, createTags, nullptr, nullptr, &errMsg);

    if (errMsg)
    {
        std::cout << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }

    return true;
}

void DatabaseAccess::close()
{
    if (m_db)
    {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
}

void DatabaseAccess::clear()
{
    char* errMsg = nullptr;
    sqlite3_exec(m_db, "DELETE FROM TAGS;", nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, "DELETE FROM PICTURES;", nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, "DELETE FROM ALBUMS;", nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, "DELETE FROM USERS;", nullptr, nullptr, &errMsg);
    if (errMsg)
    {
        std::cout << "SQL error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
    }
}

const std::list<Album> DatabaseAccess::getAlbums()
{
    return {};
}

const std::list<Album> DatabaseAccess::getAlbumsOfUser(const User&)
{
    return {};
}

void DatabaseAccess::createAlbum(const Album&)
{
}

void DatabaseAccess::deleteAlbum(const std::string&, int)
{
}

bool DatabaseAccess::doesAlbumExists(const std::string&, int)
{
    return false;
}

Album DatabaseAccess::openAlbum(const std::string&)
{
    throw std::runtime_error("openAlbum not implemented yet");
}

void DatabaseAccess::closeAlbum(Album&)
{
}

void DatabaseAccess::printAlbums()
{
    std::cout << "printAlbums not implemented\n";
}

// ==================== Pictures =========================
void DatabaseAccess::addPictureToAlbumByName(const std::string&, const Picture&)
{
}

void DatabaseAccess::removePictureFromAlbumByName(const std::string&, const std::string&)
{
}

void DatabaseAccess::tagUserInPicture(const std::string&, const std::string&, int)
{
}

void DatabaseAccess::untagUserInPicture(const std::string&, const std::string&, int)
{
}

// ==================== Users ============================
void DatabaseAccess::printUsers()
{
    std::cout << "printUsers not implemented\n";
}

User DatabaseAccess::getUser(int)
{
    throw std::runtime_error("getUser not implemented yet");
}

void DatabaseAccess::createUser(User&)
{
}

void DatabaseAccess::deleteUser(const User&)
{
}

bool DatabaseAccess::doesUserExists(int)
{
    return false;
}

// ==================== Statistics ========================
int DatabaseAccess::countAlbumsOwnedOfUser(const User&)
{
    return 0;
}

int DatabaseAccess::countAlbumsTaggedOfUser(const User&)
{
    return 0;
}

int DatabaseAccess::countTagsOfUser(const User&)
{
    return 0;
}

float DatabaseAccess::averageTagsPerAlbumOfUser(const User&)
{
    return 0.0f;
}

// ==================== Queries ===========================
User DatabaseAccess::getTopTaggedUser()
{
    throw std::runtime_error("getTopTaggedUser not implemented yet");
}

Picture DatabaseAccess::getTopTaggedPicture()
{
    throw std::runtime_error("getTopTaggedPicture not implemented yet");
}

std::list<Picture> DatabaseAccess::getTaggedPicturesOfUser(const User&)
{
    return {};
}
